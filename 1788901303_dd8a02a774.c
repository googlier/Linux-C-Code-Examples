#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int *data) {
    *data *= 2;
}

void strategyB(int *data) {
    *data += 5;
}

// Factory Design Pattern
typedef struct {
    Strategy *(*createStrategy)(void);
} StrategyFactory;

Strategy *createStrategyA(void) {
    return strategyA;
}

Strategy *createStrategyB(void) {
    return strategyB;
}

StrategyFactory strategyFactoryA = {createStrategyA};
StrategyFactory strategyFactoryB = {createStrategyB};

// Context Design Pattern
typedef struct {
    Strategy *strategy;
    int data;
} Context;

void contextSetStrategy(Context *ctx, StrategyFactory *factory) {
    ctx->strategy = factory->createStrategy();
}

void contextExecute(Context *ctx) {
    ctx->strategy(ctx->data);
}

int main() {
    srand(time(NULL));
    Context ctx;
    ctx.data = rand() % 100;
    
    int choice = rand() % 2;
    if (choice == 0) {
        contextSetStrategy(&ctx, &strategyFactoryA);
    } else {
        contextSetStrategy(&ctx, &strategyFactoryB);
    }
    
    contextExecute(&ctx);
    
    printf("Result: %d\n", ctx.data);
    
    return 0;
}