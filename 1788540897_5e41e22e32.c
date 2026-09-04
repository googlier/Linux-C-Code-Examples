#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Interface for strategy
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy A
typedef struct StrategyA {
    Strategy strategy;
} StrategyA;

void strategyAExecute(int data) {
    printf("Executing Strategy A with data: %d\n", data * 2);
}

// Concrete strategy B
typedef struct StrategyB {
    Strategy strategy;
} StrategyB;

void strategyBExecute(int data) {
    printf("Executing Strategy B with data: %d\n", data + 10);
}

// Context that uses a strategy
typedef struct Context {
    Strategy *strategy;
} Context;

void contextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void contextExecute(Context *context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    }
}

int main() {
    srand(time(NULL));
    Context context;
    int data = rand() % 100;

    // Randomly choose strategy
    if (rand() % 2 == 0) {
        StrategyA strategyA;
        strategyA.strategy.execute = strategyAExecute;
        contextSetStrategy(&context, (Strategy *)&strategyA);
    } else {
        StrategyB strategyB;
        strategyB.strategy.execute = strategyBExecute;
        contextSetStrategy(&context, (Strategy *)&strategyB);
    }

    contextExecute(&context, data);

    return 0;
}