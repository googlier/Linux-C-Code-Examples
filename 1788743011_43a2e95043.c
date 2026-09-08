#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

// Factory Pattern
typedef struct Strategy* (*StrategyFactory)();

Strategy* createStrategyA() {
    return strategyA;
}

Strategy* createStrategyB() {
    return strategyB;
}

StrategyFactory strategyFactories[] = {createStrategyA, createStrategyB};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int choice = rand() % 2;
    StrategyFactory factory = strategyFactories[choice];
    Strategy* strategy = factory();
    strategy(singleton->data);

    return 0;
}