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
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB(int data) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

Factory factoryA = { createStrategyA };
Factory factoryB = { createStrategyB };

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Singleton* singleton = getInstance();
    singleton->data = 42;

    Factory* factory;
    if (choice == 0) {
        factory = &factoryA;
    } else {
        factory = &factoryB;
    }

    Strategy* strategy = factory->createStrategy(singleton->data);
    strategy->execute(singleton->data);

    free(strategy);
    return 0;
}