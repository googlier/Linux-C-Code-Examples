#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void fillArray(Singleton* instance) {
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        instance->data[i] = rand() % 100;
    }
    instance->count = ARRAY_SIZE;
}

void printArray(Singleton* instance) {
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton* singletonInstance = getInstance();
    fillArray(singletonInstance);
    printArray(singletonInstance);
    return 0;
}