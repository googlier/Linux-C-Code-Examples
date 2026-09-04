#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern Implementation
typedef void (*Strategy)(int);

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 5);
}

// Context Pattern Implementation
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int x) {
    context->strategy(x);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    Context context;
    setStrategy(&context, strategyA);

    printf("Singleton Value: %d\n", singleton->value);
    executeStrategy(&context, singleton->value);

    setStrategy(&context, strategyB);
    executeStrategy(&context, singleton->value);

    return 0;
}