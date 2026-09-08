#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    if (context->strategy) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = {strategyA, strategyB};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    Context context;
    setStrategy(&context, &strategies[rand() % numStrategies]);

    int value = singleton->value;
    executeStrategy(&context, value);

    return 0;
}