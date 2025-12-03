#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int studentID;
    char fullName[100];
    char batch[20];         
    char membership[10];    
    char registrationDate[11]; 
    char dob[11];           
    char interest[10];      
} Student;

Student *students = NULL;
int numStudents = 0;
int capacity = 0;

void loadDatabase(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return;

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    int count = size / sizeof(Student);
    if (count == 0) { fclose(fp); return; }

    students = malloc(sizeof(Student) * count);
    if (!students) { perror("Malloc failed"); fclose(fp); return; }

    capacity = count;
    numStudents = count;
    fread(students, sizeof(Student), count, fp);
    fclose(fp);
}

void saveDatabase(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) { perror("File open failed"); return; }
    fwrite(students, sizeof(Student), numStudents, fp);
    fclose(fp);
}

void addStudent(Student s, const char *filename) {
    for (int i = 0; i < numStudents; i++) {
        if (students[i].studentID == s.studentID) {
            printf("Duplicate Student ID!\n");
            return;
        }
    }

    if (numStudents >= capacity) {
        capacity = (capacity == 0) ? 5 : capacity * 2;
        students = realloc(students, sizeof(Student) * capacity);
        if (!students) { perror("Realloc failed"); exit(1); }
    }

    students[numStudents++] = s;
    saveDatabase(filename);
    printf("Student added successfully.\n");
}

void updateStudent(int studentID, const char *newBatch, const char *newMembership, const char *filename) {
    for (int i = 0; i < numStudents; i++) {
        if (students[i].studentID == studentID) {
            if (newBatch) strcpy(students[i].batch, newBatch);
            if (newMembership) strcpy(students[i].membership, newMembership);
            saveDatabase(filename);
            printf("Student updated.\n");
            return;
        }
    }
    printf("Student ID not found.\n");
}

void deleteStudent(int studentID, const char *filename) {
    int found = 0;
    for (int i = 0; i < numStudents; i++) {
        if (students[i].studentID == studentID) {
            for (int j = i; j < numStudents - 1; j++)
                students[j] = students[j + 1];
            numStudents--;
            found = 1;
            break;
        }
    }
    if (found) {
        saveDatabase(filename);
        printf("Student deleted.\n");
    } else {
        printf("Student ID not found.\n");
    }
}

void displayAll() {
    for (int i = 0; i < numStudents; i++) {
        Student s = students[i];
        printf("ID: %d | Name: %s | Batch: %s | Membership: %s | RegDate: %s | DOB: %s | Interest: %s\n",
               s.studentID, s.fullName, s.batch, s.membership, s.registrationDate, s.dob, s.interest);
    }
}

void displayBatchReport(const char *batch, const char *membership) {
    for (int i = 0; i < numStudents; i++) {
        if (strcmp(students[i].batch, batch) == 0 &&
            (strcmp(students[i].interest, membership) == 0 || strcmp(students[i].interest, "Both") == 0)) {
            Student s = students[i];
            printf("ID: %d | Name: %s | Membership: %s | Interest: %s\n",
                   s.studentID, s.fullName, s.membership, s.interest);
        }
    }
}

void menu(const char *filename) {
    int choice;
    do {
        printf("\n1. Register Student\n2. Update Student\n3. Delete Student\n4. View All\n5. Batch Report\n6. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar(); 
        if (choice == 1) {
            Student s;
            printf("Enter Student ID: "); scanf("%d", &s.studentID); getchar();
            printf("Full Name: "); fgets(s.fullName, 100, stdin); s.fullName[strcspn(s.fullName, "\n")] = 0;
            printf("Batch: "); fgets(s.batch, 20, stdin); s.batch[strcspn(s.batch, "\n")] = 0;
            printf("Membership (IEEE/ACM): "); fgets(s.membership, 10, stdin); s.membership[strcspn(s.membership, "\n")] = 0;
            printf("Registration Date YYYY-MM-DD: "); fgets(s.registrationDate, 11, stdin); s.registrationDate[strcspn(s.registrationDate, "\n")] = 0;
            getchar();
            printf("DOB YYYY-MM-DD: "); fgets(s.dob, 11, stdin); s.dob[strcspn(s.dob, "\n")] = 0;
            getchar();
            printf("Interest (IEEE/ACM/Both): "); fgets(s.interest, 10, stdin); s.interest[strcspn(s.interest, "\n")] = 0;

            addStudent(s, filename);
        }
        else if (choice == 2) {
            int id;
            char newBatch[20], newMembership[10];
            printf("Enter Student ID to update: "); scanf("%d", &id); getchar();
            printf("New Batch (or press enter to skip): "); fgets(newBatch, 20, stdin); newBatch[strcspn(newBatch, "\n")] = 0;
            printf("New Membership (or press enter to skip): "); fgets(newMembership, 10, stdin); newMembership[strcspn(newMembership, "\n")] = 0;
            updateStudent(id, strlen(newBatch) ? newBatch : NULL, strlen(newMembership) ? newMembership : NULL, filename);
        }
        else if (choice == 3) {
            int id;
            printf("Enter Student ID to delete: "); scanf("%d", &id); getchar();
            deleteStudent(id, filename);
        }
        else if (choice == 4) {
            displayAll();
        }
        else if (choice == 5) {
            char batch[20], membership[10];
            printf("Batch: "); fgets(batch, 20, stdin); batch[strcspn(batch, "\n")] = 0;
            printf("Membership: "); fgets(membership, 10, stdin); membership[strcspn(membership, "\n")] = 0;
            displayBatchReport(batch, membership);
        }
    } while (choice != 6);

    saveDatabase(filename);
}

int main() {
    const char *filename = "members.dat";
    loadDatabase(filename);
    menu(filename);
    free(students);
    return 0;
}
