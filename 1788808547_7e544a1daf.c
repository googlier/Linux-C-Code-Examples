#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

// Factory Pattern
typedef struct StrategyFactory {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

Strategy* createStrategyA(int value) {
    Strategy *strategy = (Strategy*) malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB(int value) {
    Strategy *strategy = (Strategy*) malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

StrategyFactory factory = {
    .createStrategy = NULL
};

// Main function to demonstrate the design patterns
int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        factory.createStrategy = createStrategyA;
    } else {
        factory.createStrategy = createStrategyB;
    }

    Strategy *strategy = factory.createStrategy(rand() % 100);
    strategy->execute(rand() % 100);

    Singleton *singleton = getInstance(rand() % 100);
    printf("Singleton data: %d\n", singleton->data);

    free(strategy);
    free(singleton);

    return 0;
}