#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(0));
    factory.createInstance();
    return 0;
}