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
typedef void (*Strategy)(int*);

void strategy1(int* value) {
    *value = *value * 2;
}

void strategy2(int* value) {
    *value = *value + 10;
}

void strategy3(int* value) {
    *value = *value - 5;
}

// Context
typedef struct {
    Strategy strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy(&context->value);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Context context;
    context.value = singleton->value;

    Strategy strategies[] = {strategy1, strategy2, strategy3};
    int strategyIndex = rand() % 3;

    setStrategy(&context, strategies[strategyIndex]);
    executeStrategy(&context);

    printf("Modified Value: %d\n", context.value);

    return 0;
}