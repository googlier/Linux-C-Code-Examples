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

void strategyA(int value) {
    printf("Strategy A: Value doubled: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: Value tripled: %d\n", value * 3);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(void);
} Factory;

Strategy* createStrategyA() {
    static Strategy strategy = {strategyA};
    return &strategy;
}

Strategy* createStrategyB() {
    static Strategy strategy = {strategyB};
    return &strategy;
}

Factory factoryA = {createStrategyA};
Factory factoryB = {createStrategyB};

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Factory* factory;
    if (choice == 0) {
        factory = &factoryA;
    } else {
        factory = &factoryB;
    }

    Strategy* strategy = factory->createStrategy();
    int value = rand() % 100;

    strategy->execute(value);

    return 0;
}