#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)();
} Strategy;

// Concrete Strategy A
typedef struct StrategyA {
    Strategy base;
} StrategyA;

void strategyAExecute(Strategy *s) {
    printf("Executing Strategy A\n");
}

// Concrete Strategy B
typedef struct StrategyB {
    Strategy base;
} StrategyB;

void strategyBExecute(Strategy *s) {
    printf("Executing Strategy B\n");
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void contextSetStrategy(Context *c, Strategy *s) {
    c->strategy = s;
}

void contextExecute(Context *c) {
    c->strategy->execute(c->strategy);
}

int main() {
    srand(time(0));

    Context *context = (Context *)malloc(sizeof(Context));
    Strategy *strategy = (Strategy *)malloc(sizeof(StrategyA));

    // Randomly choose strategy
    if (rand() % 2 == 0) {
        ((StrategyA *)strategy)->base.execute = strategyAExecute;
    } else {
        ((StrategyB *)strategy)->base.execute = strategyBExecute;
    }

    contextSetStrategy(context, strategy);
    contextExecute(context);

    free(context);
    free(strategy);

    return 0;
}