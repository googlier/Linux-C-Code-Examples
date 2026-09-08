#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(int data);
} Strategy;

// Concrete strategy: StrategyA
typedef struct StrategyA {
    Strategy strategy;
} StrategyA;

void strategyA_execute(StrategyA *self, int data) {
    printf("Strategy A executed with data: %d\n", data);
}

// Concrete strategy: StrategyB
typedef struct StrategyB {
    Strategy strategy;
} StrategyB;

void strategyB_execute(StrategyB *self, int data) {
    printf("Strategy B executed with data: %d\n", data);
}

// Context struct
typedef struct Context {
    Strategy *strategy;
} Context;

// Set strategy in context
void context_setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

// Execute strategy in context
void context_execute(Context *context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    StrategyA strategyA;
    strategyA.strategy.execute = (void (*)(void *, int))strategyA_execute;

    StrategyB strategyB;
    strategyB.strategy.execute = (void (*)(void *, int))strategyB_execute;

    Context context;
    context_setStrategy(&context, &strategyA);

    int data = rand() % 100;
    context_execute(&context, data);

    context_setStrategy(&context, &strategyB);
    context_execute(&context, data);

    return 0;
}