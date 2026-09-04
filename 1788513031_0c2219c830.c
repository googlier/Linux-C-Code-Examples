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
        instance = (struct Database*) malloc(sizeof(struct Database));
        instance->data = 0;
    }
    return instance;
}

void setData(struct Database *db, int data) {
    db->data = data;
}

int getData(struct Database *db) {
    return db->data;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    struct Database *db = getInstance();
    setData(db, randomData);

    printf("Random data stored in database: %d\n", getData(db));

    return 0;
}