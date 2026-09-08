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
    printf("Strategy A: Value doubled = %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: Value halved = %d\n", value / 2);
}

void strategyC(int value) {
    printf("Strategy C: Value squared = %d\n", value * value);
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->value);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategies[3] = {strategyA, strategyB, strategyC};
    int strategyIndex = rand() % 3;

    Context context;
    context.value = singleton->value;
    setStrategy(&context, strategies[strategyIndex]);
    executeStrategy(&context);

    return 0;
}