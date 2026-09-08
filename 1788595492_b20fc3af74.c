#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabaseInstance(int data) {
    static struct Database *instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*) malloc(sizeof(struct Database));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void modifyData(struct Database *db, int newData) {
    db->data = newData;
}

int getData(struct Database *db) {
    return db->data;
}

int main() {
    srand(time(0));
    int initialData = rand() % 100;
    struct Database *db = getDatabaseInstance(initialData);
    printf("Initial Data: %d\n", getData(db));

    int newData = rand() % 100;
    modifyData(db, newData);
    printf("Modified Data: %d\n", getData(db));

    return 0;
}