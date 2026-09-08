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
        instance->data = 0;
    }
    return instance;
}

void setData(int data) {
    struct Database *db = getInstance();
    db->data = data;
}

int getData() {
    struct Database *db = getInstance();
    return db->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    setData(randomValue);
    printf("Data set to: %d\n", getData());

    return 0;
}