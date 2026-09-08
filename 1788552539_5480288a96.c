#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void addStrategy(Strategy* s, void (*func)(int)) {
    s->execute = func;
}

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)();
} Factory;

Factory* getFactory() {
    static Factory factory;
    return &factory;
}

Strategy* createStrategyA() {
    Strategy* s = malloc(sizeof(Strategy));
    addStrategy(s, strategyA);
    return s;
}

Strategy* createStrategyB() {
    Strategy* s = malloc(sizeof(Strategy));
    addStrategy(s, strategyB);
    return s;
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 2;

    Factory* factory = getFactory();
    Strategy* strategy;

    if (randomNumber == 0) {
        strategy = createStrategyA();
    } else {
        strategy = createStrategyB();
    }

    strategy->execute(42);

    free(strategy);

    return 0;
}