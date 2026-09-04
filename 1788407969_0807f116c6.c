#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*) malloc(sizeof(Singleton));
        singletonInstance->data = (int*) malloc(ARRAY_SIZE * sizeof(int));
        singletonInstance->size = ARRAY_SIZE;
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singletonInstance->data[i] = rand() % 100;
        }
    }
    return singletonInstance;
}

void printArray() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    printArray();
    return 0;
}