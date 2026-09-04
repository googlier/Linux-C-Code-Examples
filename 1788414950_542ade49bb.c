#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int data) {
    return (Strategy*)malloc(sizeof(Strategy));
}

Strategy* createStrategyB(int data) {
    return (Strategy*)malloc(sizeof(Strategy));
}

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->createStrategy = createStrategyA;
    }
    return factory;
}

int main() {
    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    Factory* factory = getFactory();
    Strategy* strategy = factory->createStrategy(10);
    strategy->execute = strategyA;
    strategy->execute(10);

    strategy = factory->createStrategy(20);
    strategy->execute = strategyB;
    strategy->execute(20);

    free(singleton);
    free(strategy);

    return 0;
}