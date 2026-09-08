#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    return &instance;
}

void fillArray(Singleton* instance, int seed) {
    srand(seed);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        instance->data[i] = rand() % 100;
    }
}

void printArray(Singleton* instance) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton* instance = getSingleton();
    fillArray(instance, time(NULL));
    printArray(instance);
    return 0;
}