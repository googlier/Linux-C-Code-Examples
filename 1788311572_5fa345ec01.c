#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete strategy A
typedef struct StrategyA {
    Strategy base;
} StrategyA;

void StrategyA_execute(void) {
    printf("Executing Strategy A\n");
}

// Concrete strategy B
typedef struct StrategyB {
    Strategy base;
} StrategyB;

void StrategyB_execute(void) {
    printf("Executing Strategy B\n");
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void Context_setStrategy(Context* ctx, Strategy* strategy) {
    ctx->strategy = strategy;
}

void Context_executeStrategy(Context* ctx) {
    if (ctx->strategy != NULL) {
        ctx->strategy->execute();
    }
}

int main() {
    srand(time(NULL));

    // Create strategies
    StrategyA strategyA = {StrategyA_execute};
    StrategyB strategyB = {StrategyB_execute};

    // Create context
    Context context;

    // Randomly select a strategy
    int choice = rand() % 2;
    if (choice == 0) {
        Context_setStrategy(&context, (Strategy*)&strategyA);
    } else {
        Context_setStrategy(&context, (Strategy*)&strategyB);
    }

    // Execute the strategy
    Context_executeStrategy(&context);

    return 0;
}