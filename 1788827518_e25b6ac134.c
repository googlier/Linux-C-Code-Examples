#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        instance.value = rand() % 100;
        instanceCount++;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createInstance() {
    getInstance();
}

Factory factory = {createInstance};

int main() {
    srand(time(0));
    factory.createInstance();
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
    return 0;
}