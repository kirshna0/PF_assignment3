#include <stdio.h>
#include <string.h>

typedef struct book {
    int id;
    int popularity;
    int lastAccess;   
} Book;

int findBook(Book shelf[], int capacity, int id) {
    for (int i = 0; i < capacity; i++) {
        if (shelf[i].id == id)
            return i;
    }
    return -1;
}

int findEmpty(Book shelf[], int capacity) {
    for (int i = 0; i < capacity; i++) {
        if (shelf[i].id == -1)
            return i;
    }
    return -1;
}

int findLeast(Book shelf[], int capacity) {
    int leastIndex = 0;
    int minAccess = shelf[0].lastAccess;

    for (int i = 1; i < capacity; i++) {
        if (shelf[i].lastAccess < minAccess) {
            minAccess = shelf[i].lastAccess;
            leastIndex = i;
        }
    }
    return leastIndex;
}

int main() {
    int capacity, Q;
    scanf("%d %d", &capacity, &Q);

    Book shelf[capacity];
    int accessresults[Q];
    int accesscount = 0;

    
    for (int i = 0; i < capacity; i++) {
        shelf[i].id = -1; 
        shelf[i].popularity = 0;
        shelf[i].lastAccess = 0;
    }

    int timer = 1; 

    while (Q--) {
        char op[10];
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {
            int id, pop;
            scanf("%d %d", &id, &pop);

            int index = findBook(shelf, capacity, id);

            if (index != -1) {
               
                shelf[index].popularity = pop;
                shelf[index].lastAccess = timer++;
            } 
            else {
                
                int empty = findEmpty(shelf, capacity);

                if (empty != -1) {
                    
                    shelf[empty].id = id;
                    shelf[empty].popularity = pop;
                    shelf[empty].lastAccess = timer++;
                } else {
                   
                    int least = findLeast(shelf, capacity);
                    shelf[least].id = id;
                    shelf[least].popularity = pop;
                    shelf[least].lastAccess = timer++;
                }
            }
        }

        else if (strcmp(op, "ACCESS") == 0) {
            int id;
            scanf("%d", &id);

            int index = findBook(shelf, capacity, id);

            if (index == -1) {
                accessresults[accesscount++] = -1;
            } else {
                accessresults[accesscount++] = shelf[index].popularity; 
                shelf[index].lastAccess = timer++; 
            }
        }
    }

    for (int i = 0; i<accesscount; i++){
        printf ("%d\n", accessresults[i]);
    }

    return 0;
}
