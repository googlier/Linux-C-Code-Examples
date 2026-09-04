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

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

Strategy* createStrategyA(int value) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB(int value) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

StrategyFactory* getStrategyFactory() {
    static StrategyFactory factory = {
        .createStrategy = NULL
    };
    if (factory.createStrategy == NULL) {
        srand(time(NULL));
        int randomValue = rand() % 2;
        if (randomValue == 0) {
            factory.createStrategy = createStrategyA;
        } else {
            factory.createStrategy = createStrategyB;
        }
    }
    return &factory;
}

int main() {
    Singleton* singleton = getInstance();
    singleton->value = 42;

    StrategyFactory* factory = getStrategyFactory();
    Strategy* strategy = factory->createStrategy(singleton->value);
    strategy->execute(singleton->value);

    free(strategy);

    return 0;
}