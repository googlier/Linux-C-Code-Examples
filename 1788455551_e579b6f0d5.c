#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

// Context Design Pattern
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    if (context->strategy) {
        context->strategy(value);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    Context context;
    setStrategy(&context, strategyA);
    executeStrategy(&context, instance->value);

    setStrategy(&context, strategyB);
    executeStrategy(&context, instance->value);

    return 0;
}