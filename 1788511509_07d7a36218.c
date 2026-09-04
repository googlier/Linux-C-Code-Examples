#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete strategy A
typedef struct StrategyA {
    Strategy strategy;
} StrategyA;

void executeA(void) {
    printf("Executing Strategy A\n");
}

// Concrete strategy B
typedef struct StrategyB {
    Strategy strategy;
} StrategyB;

void executeB(void) {
    printf("Executing Strategy B\n");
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
    Strategy *strategy;

    int choice = rand() % 2;

    if (choice == 0) {
        StrategyA *strategyA = (StrategyA *)malloc(sizeof(StrategyA));
        strategyA->strategy.execute = executeA;
        strategy = (Strategy *)strategyA;
    } else {
        StrategyB *strategyB = (StrategyB *)malloc(sizeof(StrategyB));
        strategyB->strategy.execute = executeB;
        strategy = (Strategy *)strategyB;
    }

    setStrategy(&context, strategy);
    executeContext(&context);

    if (choice == 0) {
        free(strategy);
    } else {
        free(strategy);
    }

    return 0;
}