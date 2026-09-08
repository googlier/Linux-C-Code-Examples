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
    void (*execute)(int);
} StrategyA;

// Concrete Strategy B
typedef struct StrategyB {
    Strategy base;
    void (*execute)(int);
} StrategyB;

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

// Strategy A Implementation
void strategyA_execute(Strategy *s, int data) {
    printf("Executing Strategy A with data: %d\n", data * 2);
}

// Strategy B Implementation
void strategyB_execute(Strategy *s, int data) {
    printf("Executing Strategy B with data: %d\n", data + 5);
}

// Initialize Strategy A
void initStrategyA(StrategyA *s) {
    s->base.execute = strategyA_execute;
}

// Initialize Strategy B
void initStrategyB(StrategyB *s) {
    s->base.execute = strategyB_execute;
}

// Set Strategy in Context
void setStrategy(Context *ctx, Strategy *s) {
    ctx->strategy = s;
}

// Execute Strategy
void executeStrategy(Context *ctx, int data) {
    ctx->strategy->execute(ctx->strategy, data);
}

int main() {
    srand(time(NULL));
    Context ctx;
    StrategyA strategyA;
    StrategyB strategyB;

    initStrategyA(&strategyA);
    initStrategyB(&strategyB);

    int randomStrategy = rand() % 2;

    if (randomStrategy == 0) {
        setStrategy(&ctx, (Strategy *)&strategyA);
    } else {
        setStrategy(&ctx, (Strategy *)&strategyB);
    }

    executeStrategy(&ctx, 10);

    return 0;
}