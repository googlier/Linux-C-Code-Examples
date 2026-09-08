#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Strategy Interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Concrete Strategy A
typedef struct {
    Strategy strategy;
} ConcreteStrategyA;

void executeA(int value) {
    printf("Executing strategy A: %d\n", value * 2);
}

void initConcreteStrategyA(ConcreteStrategyA *strategy) {
    strategy->strategy.execute = executeA;
}

// Concrete Strategy B
typedef struct {
    Strategy strategy;
} ConcreteStrategyB;

void executeB(int value) {
    printf("Executing strategy B: %d\n", value * 3);
}

void initConcreteStrategyB(ConcreteStrategyB *strategy) {
    strategy->strategy.execute = executeB;
}

// Context
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int value) {
    context->strategy.execute(value);
}

int main() {
    srand(time(NULL));
    int value = rand() % 100 + 1;

    Context context;
    ConcreteStrategyA strategyA;
    ConcreteStrategyB strategyB;

    initConcreteStrategyA(&strategyA);
    initConcreteStrategyB(&strategyB);

    if (value % 2 == 0) {
        setStrategy(&context, strategyA.strategy);
    } else {
        setStrategy(&context, strategyB.strategy);
    }

    executeStrategy(&context, value);

    return 0;
}