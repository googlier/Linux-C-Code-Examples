#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getInstance() {
    static struct Database *instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
enum DatabaseType {
    DATABASE_A,
    DATABASE_B
};

struct Database* createDatabase(enum DatabaseType type) {
    switch(type) {
        case DATABASE_A:
            return getInstance();
        case DATABASE_B:
            return getInstance();
        default:
            return NULL;
    }
}

int main() {
    srand(time(0));
    struct Database *db1 = createDatabase(DATABASE_A);
    struct Database *db2 = createDatabase(DATABASE_B);

    printf("Database 1 Data: %d\n", db1->data);
    printf("Database 2 Data: %d\n", db2->data);

    return 0;
}