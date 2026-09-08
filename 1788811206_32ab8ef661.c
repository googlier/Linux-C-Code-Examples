#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete strategy 1
typedef struct StrategyA {
    Strategy strategy;
} StrategyA;

void executeA(void) {
    printf("Executing strategy A\n");
}

// Concrete strategy 2
typedef struct StrategyB {
    Strategy strategy;
} StrategyB;

void executeB(void) {
    printf("Executing strategy B\n");
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    if (context->strategy) {
        context->strategy->execute();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    Context context = {NULL};

    StrategyA strategyA = {{executeA}};
    StrategyB strategyB = {{executeB}};

    if (rand() % 2 == 0) {
        setStrategy(&context, (Strategy *)&strategyA);
    } else {
        setStrategy(&context, (Strategy *)&strategyB);
    }

    executeStrategy(&context);

    return 0;
}