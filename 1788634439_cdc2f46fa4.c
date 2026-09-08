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
    printf("Executing Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyIndex = 0;

void setStrategy(int index) {
    if (index >= 0 && index < 2) {
        strategyIndex = index;
    }
}

void executeStrategy(int value) {
    strategies[strategyIndex](value);
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    Singleton *singletonInstance = getInstance(value);
    printf("Singleton Value: %d\n", singletonInstance->value);

    setStrategy(rand() % 2);
    executeStrategy(value);

    return 0;
}