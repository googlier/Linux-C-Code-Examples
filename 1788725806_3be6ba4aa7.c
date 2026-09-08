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
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

// Context using Strategy Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy *strategies[] = {strategyA, strategyB};
    int strategyIndex = rand() % 2;
    Strategy *selectedStrategy = strategies[strategyIndex];

    Context *context = (Context*) malloc(sizeof(Context));
    setStrategy(context, selectedStrategy);

    int randomValue = rand() % 50;
    printf("Random Value: %d\n", randomValue);
    executeStrategy(context, randomValue);

    free(context);

    return 0;
}