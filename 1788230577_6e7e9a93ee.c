#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)();
} Strategy;

// Concrete strategy A
typedef struct StrategyA {
    Strategy base;
} StrategyA;

void strategyA_execute(Strategy *strategy) {
    printf("Executing strategy A\n");
}

// Concrete strategy B
typedef struct StrategyB {
    Strategy base;
} StrategyB;

void strategyB_execute(Strategy *strategy) {
    printf("Executing strategy B\n");
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void context_setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void context_execute(Context *context) {
    context->strategy->execute(context->strategy);
}

// Factory to create strategies
Strategy* createStrategy(char *type) {
    if (strcmp(type, "A") == 0) {
        StrategyA *strategyA = (StrategyA *)malloc(sizeof(StrategyA));
        strategyA->base.execute = (void (*)(Strategy *))strategyA_execute;
        return (Strategy *)strategyA;
    } else if (strcmp(type, "B") == 0) {
        StrategyB *strategyB = (StrategyB *)malloc(sizeof(StrategyB));
        strategyB->base.execute = (void (*)(Strategy *))strategyB_execute;
        return (Strategy *)strategyB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Context context;
    context_setStrategy(&context, createStrategy("A"));
    context_execute(&context);

    context_setStrategy(&context, createStrategy("B"));
    context_execute(&context);

    return 0;
}