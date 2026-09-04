#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 1000;
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    free(instance);
}

void displayData(Singleton* instance) {
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(0));
    Singleton* singletonInstance = getInstance();
    displayData(singletonInstance);
    freeInstance(singletonInstance);
    return 0;
}