#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instanceCount = 0;
static void* instances[MAX_INSTANCES];

void* getInstance() {
    if (instanceCount < MAX_INSTANCES) {
        void* instance = malloc(sizeof(int));
        instances[instanceCount++] = instance;
        return instance;
    }
    return NULL;
}

void freeAllInstances() {
    for (int i = 0; i < instanceCount; i++) {
        free(instances[i]);
    }
    instanceCount = 0;
}

// Problem: Generate a random number between 1 and 100 and return it

int generateRandomNumber() {
    srand(time(NULL));
    return rand() % 100 + 1;
}

int main() {
    void* instance = getInstance();
    if (instance) {
        printf("Random number: %d\n", generateRandomNumber());
        freeAllInstances();
    } else {
        printf("Failed to get instance\n");
    }
    return 0;
}