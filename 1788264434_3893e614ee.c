#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)()();
} Factory;

int createSingletonInstance() {
    return getInstance()->value;
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
    printf("Factory Singleton Value: %d\n", factory.createInstance());
    return 0;
}