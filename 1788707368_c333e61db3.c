#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton *nextInstance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance[instanceCount].value = rand();
        instance[instanceCount].nextInstance = NULL;
        instanceCount++;
    }
    return &instance[instanceCount - 1];
}

void setValue(Singleton *singleton, int value) {
    singleton->value = value;
}

int getValue(Singleton *singleton) {
    return singleton->value;
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    setValue(singleton, 42);
    printf("Singleton value: %d\n", getValue(singleton));
    return 0;
}