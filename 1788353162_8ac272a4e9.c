#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabaseInstance() {
    static struct Database *db = NULL;
    if (db == NULL) {
        db = (struct Database*)malloc(sizeof(struct Database));
        if (db != NULL) {
            srand(time(NULL));
            db->data = rand() % 100;
            db->instance = db;
        }
    }
    return db;
}

int main() {
    struct Database *db1 = getDatabaseInstance();
    struct Database *db2 = getDatabaseInstance();
    printf("Database instance 1 data: %d\n", db1->data);
    printf("Database instance 2 data: %d\n", db2->data);
    printf("Both instances are the same: %d\n", (db1 == db2));
    return 0;
}