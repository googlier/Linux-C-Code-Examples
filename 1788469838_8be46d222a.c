#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instanceCount;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCES) {
        instance.data = data;
        instance.instanceCount++;
    }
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

void strategyC(int data) {
    printf("Strategy C executed with data: %d\n", data);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int data) {
    static Strategy strategy;
    strategy.execute = strategyA;
    return &strategy;
}

Strategy* createStrategyB(int data) {
    static Strategy strategy;
    strategy.execute = strategyB;
    return &strategy;
}

Strategy* createStrategyC(int data) {
    static Strategy strategy;
    strategy.execute = strategyC;
    return &strategy;
}

Factory* createFactory(int strategyType) {
    static Factory factory;
    if (strategyType == 1) {
        factory.createStrategy = createStrategyA;
    } else if (strategyType == 2) {
        factory.createStrategy = createStrategyB;
    } else {
        factory.createStrategy = createStrategyC;
    }
    return &factory;
}

int main() {
    srand(time(NULL));

    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    int strategyType = rand() % 3 + 1;
    Factory* factory = createFactory(strategyType);
    Strategy* strategy = factory->createStrategy(data);
    strategy->execute(data);

    return 0;
}