#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Pattern Implementation
typedef struct {
    void (*create)();
} FactoryMethod;

void createObjectA() {
    Singleton* instance = getInstance();
    instance->data = 10;
}

void createObjectB() {
    Singleton* instance = getInstance();
    instance->data = 20;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton* instance = getInstance();
    printf("Strategy A executed, data: %d\n", instance->data);
}

void strategyB() {
    Singleton* instance = getInstance();
    printf("Strategy B executed, data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    instance->data = 5;
    printf("Singleton data: %d\n", instance->data);

    // Factory Method Pattern Usage
    FactoryMethod factory;
    if (rand() % 2 == 0) {
        factory.create = createObjectA;
    } else {
        factory.create = createObjectB;
    }
    factory.create();

    // Strategy Pattern Usage
    Strategy* strategy;
    if (rand() % 2 == 0) {
        strategy = strategyA;
    } else {
        strategy = strategyB;
    }
    strategy();

    return 0;
}