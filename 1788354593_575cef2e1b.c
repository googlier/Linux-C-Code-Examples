#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Interface for strategy
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete strategy A
typedef struct StrategyA {
    Strategy base;
} StrategyA;

void executeStrategyA(void) {
    printf("Executing Strategy A\n");
}

void initStrategyA(StrategyA *strategyA) {
    strategyA->base.execute = executeStrategyA;
}

// Concrete strategy B
typedef struct StrategyB {
    Strategy base;
} StrategyB;

void executeStrategyB(void) {
    printf("Executing Strategy B\n");
}

void initStrategyB(StrategyB *strategyB) {
    strategyB->base.execute = executeStrategyB;
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeContext(Context *context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    Context context;
    StrategyA strategyA;
    StrategyB strategyB;

    initStrategyA(&strategyA);
    initStrategyB(&strategyB);

    if (rand() % 2 == 0) {
        setStrategy(&context, (Strategy *)&strategyA);
    } else {
        setStrategy(&context, (Strategy *)&strategyB);
    }

    executeContext(&context);

    return 0;
}