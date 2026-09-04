#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instanceCount++;
    }

    return instance;
}

void freeInstance(Singleton* instance) {
    if (instance) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number and store it in a singleton instance

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);

    freeInstance(singleton);

    return 0;
}