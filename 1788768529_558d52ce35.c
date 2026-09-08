#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A with data: %d\n", x);
}

void strategyB(int x) {
    printf("Executing strategy B with data: %d\n", x);
}

// Factory Method Design Pattern
typedef struct {
    Strategy* (*createStrategy)();
} Factory;

Strategy* createStrategyA() {
    Strategy* strategy = malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB() {
    Strategy* strategy = malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

Factory* createFactory() {
    static Factory factory = {createStrategyA, createStrategyB};
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    Strategy* strategy;

    if (rand() % 2 == 0) {
        strategy = factory->createStrategyA();
    } else {
        strategy = factory->createStrategyB();
    }

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    strategy->execute(singleton->data);

    free(strategy);

    return 0;
}