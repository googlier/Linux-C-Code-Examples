#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabaseInstance() {
    static struct Database db;
    if (db.instance == NULL) {
        db.instance = &db;
        db.data = rand() % 100;
    }
    return db.instance;
}

int main() {
    srand(time(0));
    struct Database *db1 = getDatabaseInstance();
    struct Database *db2 = getDatabaseInstance();
    printf("Data in database: %d\n", db1->data);
    if (db1 == db2) {
        printf("Both pointers point to the same instance\n");
    } else {
        printf("Both pointers point to different instances\n");
    }
    return 0;
}