#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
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
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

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

StrategyFactory* getStrategyFactory(int choice) {
    static StrategyFactory* factory = NULL;
    if (factory == NULL) {
        factory = (StrategyFactory*)malloc(sizeof(StrategyFactory));
        if (choice == 1) {
            factory->createStrategy = createStrategyA;
        } else if (choice == 2) {
            factory->createStrategy = createStrategyB;
        }
    }
    return factory;
}

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;
    StrategyFactory* factory = getStrategyFactory(choice);
    Strategy* strategy = factory->createStrategy(rand() % 100);
    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton data: %d\n", singleton->data);
    strategy->execute(singleton->data);
    return 0;
}