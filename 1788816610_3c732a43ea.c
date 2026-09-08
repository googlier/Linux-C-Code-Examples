#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + value);
}

// Factory Pattern
typedef struct {
    Strategy* (*createStrategy)();
} Factory;

Strategy* createStrategyA() {
    return strategyA;
}

Strategy* createStrategyB() {
    return strategyB;
}

Factory factoryA = {createStrategyA};
Factory factoryB = {createStrategyB};

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Strategy* strategy = factoryA.createStrategy();
    strategy->execute(singletonInstance->value);

    strategy = factoryB.createStrategy();
    strategy->execute(singletonInstance->value);

    return 0;
}