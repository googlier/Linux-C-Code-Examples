#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void initializeSingleton() {
    Singleton *instance = getInstance();
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        instance->data[i] = rand() % 100;
    }
    instance->count = ARRAY_SIZE;
}

void printSingletonData() {
    Singleton *instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    initializeSingleton();
    printSingletonData();
    return 0;
}