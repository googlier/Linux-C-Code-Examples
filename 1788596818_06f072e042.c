#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = NULL;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

void executeStrategy(Strategy *strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->data);

    Strategy* strategy;
    if (randomValue % 2 == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    executeStrategy(strategy, randomValue);

    free(singleton);
    free(strategy);

    return 0;
}