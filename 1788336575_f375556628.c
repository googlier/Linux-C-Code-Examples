#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    Singleton* instance = getInstance();
    instance->value = rand() % 100;
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(NULL));
    factory.createInstance();
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
    return 0;
}