#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* singletonInstance = NULL;
int instanceCount = 0;

Singleton* getInstance(int value) {
    if (instanceCount < MAX_INSTANCES) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->value = value;
        instanceCount++;
    }
    return singletonInstance;
}

void freeInstance() {
    if (singletonInstance != NULL) {
        free(singletonInstance);
        singletonInstance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance
int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;
    Singleton* instance = getInstance(randomValue);
    printf("Singleton Instance Value: %d\n", instance->value);
    freeInstance();
    return 0;
}