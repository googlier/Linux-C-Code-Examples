#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instanceCount;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instances[MAX_INSTANCES] = {NULL};
    int instanceIndex = data % MAX_INSTANCES;
    if (instances[instanceIndex] == NULL) {
        instances[instanceIndex] = (Singleton*)malloc(sizeof(Singleton));
        instances[instanceIndex]->data = data;
        instances[instanceIndex]->instanceCount = 1;
    } else {
        instances[instanceIndex]->instanceCount++;
    }
    return instances[instanceIndex];
}

// Problem: Generate and print a random number between 1 and 100 using Singleton pattern

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;

    Singleton* singletonInstance = getInstance(randomNumber);

    printf("Random Number: %d\n", singletonInstance->data);
    printf("Instance Count: %d\n", singletonInstance->instanceCount);

    return 0;
}