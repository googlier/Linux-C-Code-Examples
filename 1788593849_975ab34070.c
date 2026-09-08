#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing Strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Executing Strategy B: %d\n", x);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Strategy strategies[2] = {strategyA, strategyB};
    Context context;
    context.strategy = strategies[rand() % 2];

    Singleton* instance = getInstance();
    instance->value = rand() % 100;

    printf("Singleton Value: %d\n", instance->value);
    executeStrategy(&context, instance->value);

    return 0;
}