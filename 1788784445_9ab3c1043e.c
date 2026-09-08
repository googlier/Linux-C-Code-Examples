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

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void strategyC() {
    printf("Executing Strategy C\n");
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

StrategyFactory* getFactory() {
    static StrategyFactory factory;
    factory.createStrategy = [factory](int choice) -> Strategy* {
        switch (choice) {
            case 1: return (Strategy*)strategyA;
            case 2: return (Strategy*)strategyB;
            case 3: return (Strategy*)strategyC;
            default: return (Strategy*)strategyA;
        }
    };
    return &factory;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    StrategyFactory* factory = getFactory();
    Strategy* strategy = factory->createStrategy(rand() % 3 + 1);
    strategy->execute();

    return 0;
}