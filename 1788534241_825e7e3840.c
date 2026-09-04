#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Method Pattern
typedef struct {
    void (*create)();
} Factory;

void createProductA() {
    Singleton* instance = getInstance();
    printf("Product A: Value = %d\n", instance->value);
}

void createProductB() {
    Singleton* instance = getInstance();
    printf("Product B: Value = %d\n", instance->value);
}

Factory factoryA = {createProductA};
Factory factoryB = {createProductB};

int main() {
    srand(time(NULL));

    Factory* factories[] = {&factoryA, &factoryB};
    Factory* selectedFactory = factories[rand() % 2];

    selectedFactory->create();

    return 0;
}