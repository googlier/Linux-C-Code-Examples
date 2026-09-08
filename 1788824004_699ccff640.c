#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabaseInstance() {
    static struct Database *instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*) malloc(sizeof(struct Database));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Database *db1 = getDatabaseInstance();
    struct Database *db2 = getDatabaseInstance();

    printf("Data from db1: %d\n", db1->data);
    printf("Data from db2: %d\n", db2->data);

    if (db1 == db2) {
        printf("Both instances point to the same memory location\n");
    } else {
        printf("Different instances\n");
    }

    return 0;
}