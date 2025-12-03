#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 2
#define MAX_LINE_LENGTH 1024

void insertLine(char ***lines, int *numLines, int *capacity, int index, const char *text);
void deleteLine(char **lines, int *numLines, int index);
void printAllLines(char **lines, int numLines);
void freeAll(char **lines, int numLines);
void shrinkToFit(char ***lines, int *capacity, int numLines);
void saveToFile(char **lines, int numLines, const char *filename);
char **loadFromFile(const char *filename, int *numLines, int *capacity);

int main() {
    char **lines = malloc(sizeof(char*) * INITIAL_CAPACITY);
    if (!lines) { perror("Malloc failed"); return 1; }

    int numLines = 0;
    int capacity = INITIAL_CAPACITY;
    char input[MAX_LINE_LENGTH];

    while (1) {
        printf("> ");
        if (!fgets(input, MAX_LINE_LENGTH, stdin)) break;

        int i = 0;
        while (input[i] == ' ') i++;
        if (input[i] == '\0') continue;

        if (strncmp(&input[i], "INSERT", 6) == 0) {
            i += 6;
            while (input[i] == ' ') i++;

            int index = 0;
            int j = 0;
            while (input[i] >= '0' && input[i] <= '9') {
                index = index * 10 + (input[i] - '0');
                i++;
            }

            while (input[i] == ' ') i++;
            char *text = &input[i];
            int len = 0;
            while (text[len] != '\0' && text[len] != '\n') len++;
            text[len] = '\0';

            insertLine(&lines, &numLines, &capacity, index, text);
        }
        else if (strncmp(&input[i], "DELETE", 6) == 0) {
            i += 6;
            while (input[i] == ' ') i++;
            int index = 0;
            while (input[i] >= '0' && input[i] <= '9') {
                index = index * 10 + (input[i] - '0');
                i++;
            }
            deleteLine(lines, &numLines, index);
        }
        else if (strncmp(&input[i], "PRINT", 5) == 0) {
            printAllLines(lines, numLines);
        }
        else if (strncmp(&input[i], "SHRINK", 6) == 0) {
            shrinkToFit(&lines, &capacity, numLines);
        }
        else if (strncmp(&input[i], "SAVE", 4) == 0) {
            i += 4;
            while (input[i] == ' ') i++;
            char filename[256];
            int k = 0;
            while (input[i] != '\0' && input[i] != '\n') filename[k++] = input[i++];
            filename[k] = '\0';
            saveToFile(lines, numLines, filename);
        }
        else if (strncmp(&input[i], "LOAD", 4) == 0) {
            i += 4;
            while (input[i] == ' ') i++;
            char filename[256];
            int k = 0;
            while (input[i] != '\0' && input[i] != '\n') filename[k++] = input[i++];
            filename[k] = '\0';
            freeAll(lines, numLines);
            lines = loadFromFile(filename, &numLines, &capacity);
            if (!lines) return 1;
        }
        else if (strncmp(&input[i], "EXIT", 4) == 0) {
            break;
        }
        else {
            printf("Unknown command\n");
        }
    }

    freeAll(lines, numLines);
    return 0;
}

void insertLine(char ***lines, int *numLines, int *capacity, int index, const char *text) {
    if (index < 0 || index > *numLines) { printf("Invalid index\n"); return; }
    if (*numLines >= *capacity) {
        char **temp = realloc(*lines, sizeof(char*) * (*capacity * 2));
        if (!temp) { perror("Realloc failed"); exit(1); }
        *lines = temp;
        *capacity *= 2;
    }

    for (int i = *numLines; i > index; i--) {
        (*lines)[i] = (*lines)[i - 1];
    }

    int len = 0;
    while (text[len] != '\0') len++;
    (*lines)[index] = malloc(len + 1);
    if (!(*lines)[index]) { perror("Malloc failed"); exit(1); }

    for (int i = 0; i <= len; i++) {
        (*lines)[index][i] = text[i];
    }

    (*numLines)++;
}

void deleteLine(char **lines, int *numLines, int index) {
    if (index < 0 || index >= *numLines) { printf("Invalid index\n"); return; }
    free(lines[index]);
    for (int i = index; i < *numLines - 1; i++) {
        lines[i] = lines[i + 1];
    }
    (*numLines)--;
}

void printAllLines(char **lines, int numLines) {
    for (int i = 0; i < numLines; i++) {
        printf("%d: %s\n", i, lines[i]);
    }
}

void freeAll(char **lines, int numLines) {
    for (int i = 0; i < numLines; i++) free(lines[i]);
    free(lines);
}

void shrinkToFit(char ***lines, int *capacity, int numLines) {
    if (numLines == *capacity) return;
    char **temp = realloc(*lines, sizeof(char*) * numLines);
    if (!temp && numLines > 0) { perror("Realloc failed"); exit(1); }
    *lines = temp;
    *capacity = numLines;
}

void saveToFile(char **lines, int numLines, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) { perror("File open failed"); return; }
    for (int i = 0; i < numLines; i++) {
        for (int j = 0; lines[i][j] != '\0'; j++) {
            fputc(lines[i][j], fp);
        }
        fputc('\n', fp);
    }
    fclose(fp);
}

char **loadFromFile(const char *filename, int *numLines, int *capacity) {
    FILE *fp = fopen(filename, "r");
    if (!fp) { perror("File open failed"); return NULL; }
    char **lines = malloc(sizeof(char*) * INITIAL_CAPACITY);
    if (!lines) { perror("Malloc failed"); fclose(fp); return NULL; }

    int cap = INITIAL_CAPACITY, count = 0;
    char buffer[MAX_LINE_LENGTH];

    while (fgets(buffer, MAX_LINE_LENGTH, fp)) {
        int len = 0;
        while (buffer[len] != '\0' && buffer[len] != '\n') len++;

        if (count >= cap) {
            char **temp = realloc(lines, sizeof(char*) * cap * 2);
            if (!temp) { perror("Realloc failed"); fclose(fp); freeAll(lines, count); return NULL; }
            lines = temp;
            cap *= 2;
        }

        lines[count] = malloc(len + 1);
        if (!lines[count]) { perror("Malloc failed"); fclose(fp); freeAll(lines, count); return NULL; }
        for (int i = 0; i <= len; i++) lines[count][i] = buffer[i];
        lines[count][len] = '\0';
        count++;
    }

    fclose(fp);
    *numLines = count;
    *capacity = cap;
    return lines;
}
