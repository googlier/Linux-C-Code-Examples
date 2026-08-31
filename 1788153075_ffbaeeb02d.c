#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->value = value;
        }
        instanceCount++;
    }

    return instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

void freeInstance(Singleton* instance) {
    if (instance != NULL) {
        free(instance);
    }
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* singletonInstance = getInstance(randomValue);
    printf("Initial Value: %d\n", getValue(singletonInstance));

    setValue(singletonInstance, randomValue * 2);
    printf("Updated Value: %d\n", getValue(singletonInstance));

    freeInstance(singletonInstance);
    return 0;
}