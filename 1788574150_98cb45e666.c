#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

static Singleton* instance = NULL;
static int instanceCount = 0;

Singleton* getInstance() {
    if (instanceCount < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->value = rand() % 100;
            instanceCount++;
        }
    }
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instanceCount = 0;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton object
int main() {
    srand(time(0));
    Singleton* mySingleton = getInstance();
    printf("Random number: %d\n", mySingleton->value);
    releaseInstance();
    return 0;
}