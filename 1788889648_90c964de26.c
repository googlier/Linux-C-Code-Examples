#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int count;
    int *iterator;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
        instance->iterator = instance->data;
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

void resetIterator(Singleton *instance) {
    instance->iterator = instance->data;
}

int getNext(Singleton *instance) {
    if (instance->iterator < instance->data + SIZE) {
        return *instance->iterator++;
    }
    return -1;
}

int main() {
    Singleton *singleton = getInstance();
    printf("Random numbers:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    resetIterator(singleton);
    printf("Next 5 numbers:\n");
    for (int i = 0; i < 5; i++) {
        printf("%d ", getNext(singleton));
    }
    printf("\n");

    free(singleton);
    return 0;
}