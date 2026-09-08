#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    return &instance;
}

void initializeSingleton() {
    Singleton* instance = getSingleton();
    instance->count = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        instance->data[i] = rand() % 100;
    }
}

void printSingletonData() {
    Singleton* instance = getSingleton();
    printf("Singleton Data: ");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initializeSingleton();
    printSingletonData();
    return 0;
}