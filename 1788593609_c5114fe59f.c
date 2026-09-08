#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int *data;
    int size;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance->size = 0;
    }
    return instance;
}

void populateArray(Singleton *instance) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        instance->data[i] = rand() % 100;
    }
    instance->size = ARRAY_SIZE;
}

void printArray(Singleton *instance) {
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Singleton *singletonInstance = getInstance();
    populateArray(singletonInstance);
    printArray(singletonInstance);
    return 0;
}