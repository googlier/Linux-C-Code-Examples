#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x * x);
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(void);
} StrategyFactory;

Strategy* createStrategyA(void) {
    return (Strategy*)strategyA;
}

Strategy* createStrategyB(void) {
    return (Strategy*)strategyB;
}

StrategyFactory factoryA = {createStrategyA};
StrategyFactory factoryB = {createStrategyB};

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    StrategyFactory* strategyFactory = (rand() % 2) ? &factoryA : &factoryB;
    Strategy* strategy = strategyFactory->createStrategy();

    strategy(instance->value);

    return 0;
}