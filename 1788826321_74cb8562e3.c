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

// Factory Method Design Pattern
typedef struct {
    int (*createInstance)()();
} Factory;

int createInstanceImpl() {
    return getInstance()->value;
}

Factory factory = {createInstanceImpl};

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    int instanceValue = factory.createInstance();
    printf("Factory Instance Value: %d\n", instanceValue);

    return 0;
}