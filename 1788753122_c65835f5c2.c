#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct {
    void (*execute)();
} Strategy;

typedef struct {
    Strategy strategy;
} Context;

void StrategyA_execute() {
    printf("Executing strategy A\n");
}

void StrategyB_execute() {
    printf("Executing strategy B\n");
}

void Context_setStrategy(Context *ctx, Strategy strategy) {
    ctx->strategy = strategy;
}

void Context_executeStrategy(Context *ctx) {
    ctx->strategy.execute();
}

int main() {
    srand(time(0));
    Context ctx;
    Strategy strategy = (rand() % 2 == 0) ? (Strategy){StrategyA_execute} : (Strategy){StrategyB_execute};
    Context_setStrategy(&ctx, strategy);
    Context_executeStrategy(&ctx);
    return 0;
}