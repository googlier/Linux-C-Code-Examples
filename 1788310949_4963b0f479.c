#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

void executeStrategy(Strategy strategy, int value) {
    strategy(value);
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = {strategyA, strategyB};
    int strategyIndex = rand() % 2;
    executeStrategy(strategies[strategyIndex], singleton->value);

    return 0;
}