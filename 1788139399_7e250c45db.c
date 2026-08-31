```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)();
} Strategy;

// Concrete Strategy A
typedef struct StrategyA {
    Strategy strategy;
} StrategyA;

void strategyAExecute() {
    printf("Executing Strategy A\n");
}

void strategyAInit(StrategyA* sa) {
    sa->strategy.execute = strategyAExecute;
}

// Concrete Strategy B
typedef struct StrategyB {
    Strategy strategy;
} StrategyB;

void strategyBExecute() {
    printf("Executing Strategy B\n");
}

void strategyBInit(StrategyB* sb) {
    sb->strategy.execute = strategyBExecute;
}

// Context
typedef struct Context {
    Strategy strategy;
} Context;

void contextSetStrategy(Context* ctx, Strategy strategy) {
    ctx->strategy = strategy;
}

void contextExecute(Context* ctx) {
    ctx->strategy.execute();
}

int main() {
    srand(time(0));
    Context ctx;
    StrategyA sa;
    StrategyB sb;

    strategyAInit(&sa);
    strategyBInit(&sb);

    if (rand() % 2 == 0) {
        contextSetStrategy(&ctx, sa.strategy);
    } else {
        contextSetStrategy(&ctx, sb.strategy);
    }

    contextExecute(&ctx);

    return 0;
}
```