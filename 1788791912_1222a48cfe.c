#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCE];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        instance[instanceCount].value = rand() % 100;
        instance[instanceCount].count = 1;
        instanceCount++;
    }
    return instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->value;
}

void incrementValue() {
    Singleton* instance = getInstance();
    instance->value++;
    instance->count++;
}

int main() {
    srand(time(NULL));
    incrementValue();
    incrementValue();
    printf("Value: %d\n", getValue());
    return 0;
}