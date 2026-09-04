#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabaseInstance() {
    static struct Database *instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*) malloc(sizeof(struct Database));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Database *db = getDatabaseInstance();
    printf("Database data: %d\n", db->data);
    return 0;
}