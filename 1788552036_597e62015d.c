#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Executing Strategy A: %d\n", value * 2);
}

void StrategyB(int value) {
    printf("Executing Strategy B: %d\n", value * 3);
}

void StrategyC(int value) {
    printf("Executing Strategy C: %d\n", value * 5);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void ContextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void ContextExecute(Context *context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy strategies[] = {StrategyA, StrategyB, StrategyC};

    int value = rand() % 100;

    // Randomly select a strategy
    int strategy_index = rand() % 3;
    ContextSetStrategy(&context, (Strategy*)&strategies[strategy_index]);

    ContextExecute(&context, value);

    return 0;
}