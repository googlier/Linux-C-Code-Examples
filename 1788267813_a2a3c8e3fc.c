#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)();
} Strategy;

// Concrete strategy 1
typedef struct ConcreteStrategyA {
    Strategy base;
} ConcreteStrategyA;

void ConcreteStrategyA_execute(Strategy *self) {
    ConcreteStrategyA *ctx = (ConcreteStrategyA *)self;
    printf("Executing strategy A\n");
}

// Concrete strategy 2
typedef struct ConcreteStrategyB {
    Strategy base;
} ConcreteStrategyB;

void ConcreteStrategyB_execute(Strategy *self) {
    ConcreteStrategyB *ctx = (ConcreteStrategyB *)self;
    printf("Executing strategy B\n");
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void Context_setStrategy(Context *ctx, Strategy *strategy) {
    ctx->strategy = strategy;
}

void Context_executeStrategy(Context *ctx) {
    if (ctx->strategy) {
        ctx->strategy->execute(ctx->strategy);
    }
}

int main() {
    srand(time(NULL));

    Context ctx;

    if (rand() % 2 == 0) {
        ConcreteStrategyA strategyA;
        strategyA.base.execute = ConcreteStrategyA_execute;
        Context_setStrategy(&ctx, (Strategy *)&strategyA);
    } else {
        ConcreteStrategyB strategyB;
        strategyB.base.execute = ConcreteStrategyB_execute;
        Context_setStrategy(&ctx, (Strategy *)&strategyB);
    }

    Context_executeStrategy(&ctx);

    return 0;
}