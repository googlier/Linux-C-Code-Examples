#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct {
    void (*execute)(void);
} Strategy;

// Concrete strategy 1
typedef struct {
    Strategy base;
} ConcreteStrategy1;

void ConcreteStrategy1_execute(Strategy *base) {
    printf("Executing strategy 1\n");
}

// Concrete strategy 2
typedef struct {
    Strategy base;
} ConcreteStrategy2;

void ConcreteStrategy2_execute(Strategy *base) {
    printf("Executing strategy 2\n");
}

// Context
typedef struct {
    Strategy *strategy;
} Context;

void Context_setStrategy(Context *ctx, Strategy *strategy) {
    ctx->strategy = strategy;
}

void Context_executeStrategy(Context *ctx) {
    ctx->strategy->execute(ctx->strategy);
}

// Factory to create random strategies
Strategy* createRandomStrategy() {
    srand(time(NULL));
    int random = rand() % 2;
    if (random == 0) {
        ConcreteStrategy1 *strategy = (ConcreteStrategy1 *)malloc(sizeof(ConcreteStrategy1));
        strategy->base.execute = ConcreteStrategy1_execute;
        return (Strategy *)strategy;
    } else {
        ConcreteStrategy2 *strategy = (ConcreteStrategy2 *)malloc(sizeof(ConcreteStrategy2));
        strategy->base.execute = ConcreteStrategy2_execute;
        return (Strategy *)strategy;
    }
}

int main() {
    Context ctx;
    Strategy *strategy = createRandomStrategy();
    Context_setStrategy(&ctx, strategy);
    Context_executeStrategy(&ctx);
    free(strategy);
    return 0;
}