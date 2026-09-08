#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.value == 0) {
        instance.value = rand() % MAX_VALUE;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d + 10 = %d\n", value, value + 10);
}

void strategyC(int value) {
    printf("Strategy C: %d / 2 = %.2f\n", value, (float)value / 2);
}

// Factory Pattern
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

Strategy* createStrategyC(int value) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyC;
    return strategy;
}

StrategyFactory strategyFactory = {
    .createStrategy = NULL
};

void setStrategyFactory(StrategyFactory factory) {
    strategyFactory = factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int value = singleton->value;

    Strategy* strategy = NULL;
    int choice = rand() % 3;

    switch (choice) {
        case 0:
            setStrategyFactory((StrategyFactory){.createStrategy = createStrategyA});
            strategy = strategyFactory.createStrategy(value);
            break;
        case 1:
            setStrategyFactory((StrategyFactory){.createStrategy = createStrategyB});
            strategy = strategyFactory.createStrategy(value);
            break;
        case 2:
            setStrategyFactory((StrategyFactory){.createStrategy = createStrategyC});
            strategy = strategyFactory.createStrategy(value);
            break;
    }

    if (strategy != NULL) {
        strategy->execute(value);
    }

    free(strategy);

    return 0;
}