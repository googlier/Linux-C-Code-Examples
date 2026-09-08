#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete Strategy A
typedef struct StrategyA {
    Strategy base;
    int value;
} StrategyA;

void strategyAExecute(Strategy *s) {
    StrategyA *sa = (StrategyA *)s;
    printf("Executing Strategy A with value: %d\n", sa->value);
}

// Concrete Strategy B
typedef struct StrategyB {
    Strategy base;
    int value;
} StrategyB;

void strategyBExecute(Strategy *s) {
    StrategyB *sb = (StrategyB *)s;
    printf("Executing Strategy B with value: %d\n", sb->value);
}

// Context
typedef struct Context {
    Strategy *strategy;
    int value;
} Context;

void contextSetStrategy(Context *c, Strategy *s) {
    c->strategy = s;
}

void contextExecute(Context *c) {
    c->strategy->execute(c->strategy);
}

int main() {
    srand(time(NULL));

    Context context;
    context.value = rand() % 100;

    StrategyA strategyA = {{strategyAExecute}, context.value};
    StrategyB strategyB = {{strategyBExecute}, context.value};

    contextSetStrategy(&context, (Strategy *)&strategyA);
    contextExecute(&context);

    contextSetStrategy(&context, (Strategy *)&strategyB);
    contextExecute(&context);

    return 0;
}