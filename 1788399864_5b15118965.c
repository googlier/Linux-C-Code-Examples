#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

Strategy strategies[] = { { strategyA }, { strategyB } };

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int value) {
    return &(strategies[0]);
}

Strategy* createStrategyB(int value) {
    return &(strategies[1]);
}

Factory factories[] = { { createStrategyA }, { createStrategyB } };

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton *singleton = getInstance(value);
    printf("Singleton value: %d\n", singleton->value);

    int strategyIndex = rand() % 2;
    Strategy *strategy = factories[strategyIndex].createStrategy(value);
    strategy->execute(value);

    return 0;
}