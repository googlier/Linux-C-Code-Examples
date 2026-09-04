#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete Strategy A
typedef struct StrategyA {
    Strategy strategy;
    int data;
} StrategyA;

void executeA(Strategy *strategy) {
    StrategyA *s = (StrategyA *)strategy;
    printf("Executing Strategy A with data: %d\n", s->data);
}

// Concrete Strategy B
typedef struct StrategyB {
    Strategy strategy;
    int data;
} StrategyB;

void executeB(Strategy *strategy) {
    StrategyB *s = (StrategyB *)strategy;
    printf("Executing Strategy B with data: %d\n", s->data);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeContext(Context *context, int data) {
    context->strategy->execute(context->strategy);
}

int main() {
    srand(time(NULL));

    Context context;

    Strategy *strategyA = (Strategy *)malloc(sizeof(StrategyA));
    strategyA->execute = executeA;
    ((StrategyA *)strategyA)->data = rand() % 100;

    Strategy *strategyB = (Strategy *)malloc(sizeof(StrategyB));
    strategyB->execute = executeB;
    ((StrategyB *)strategyB)->data = rand() % 100;

    setStrategy(&context, strategyA);
    executeContext(&context, 0);

    setStrategy(&context, strategyB);
    executeContext(&context, 0);

    free(strategyA);
    free(strategyB);

    return 0;
}