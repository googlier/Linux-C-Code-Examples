#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeA() {
    printf("Executing Strategy A\n");
}

void executeB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {executeA, executeB};

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

Strategy* createStrategyA(int value) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = executeA;
    return strategy;
}

Strategy* createStrategyB(int value) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = executeB;
    return strategy;
}

StrategyFactory factory = {createStrategyA, createStrategyB};

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int strategyIndex = rand() % MAX_INSTANCE;
    Strategy* strategy = factory.createStrategy(strategyIndex);
    strategy->execute();

    free(singleton);
    free(strategy);

    return 0;
}