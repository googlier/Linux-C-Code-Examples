#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)();
} Strategy;

// Concrete strategy A
typedef struct StrategyA {
    Strategy strategy;
    int value;
} StrategyA;

void executeA(void *data) {
    StrategyA *strategy = (StrategyA *)data;
    printf("Executing Strategy A with value: %d\n", strategy->value);
}

// Concrete strategy B
typedef struct StrategyB {
    Strategy strategy;
    int value;
} StrategyB;

void executeB(void *data) {
    StrategyB *strategy = (StrategyB *)data;
    printf("Executing Strategy B with value: %d\n", strategy->value);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy->execute(context->strategy);
}

int main() {
    srand(time(NULL));

    Context context;
    StrategyA strategyA = {{executeA}, rand() % 100};
    StrategyB strategyB = {{executeB}, rand() % 100};

    int choice = rand() % 2;

    if (choice == 0) {
        setStrategy(&context, (Strategy *)&strategyA);
    } else {
        setStrategy(&context, (Strategy *)&strategyB);
    }

    executeStrategy(&context);

    return 0;
}