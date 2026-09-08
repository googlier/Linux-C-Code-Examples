#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num * num);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num * 2);
}

// Context
typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(Context*, Strategy*);
    void (*executeStrategy)(Context*, int);
} Context;

void setStrategy(Context* ctx, Strategy* strategy) {
    ctx->strategy = strategy;
}

void executeStrategy(Context* ctx, int num) {
    ctx->strategy->execute(num);
}

int main() {
    srand(time(NULL));

    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    Context ctx;
    ctx.strategy = &strategyA;
    ctx.setStrategy = setStrategy;
    ctx.executeStrategy = executeStrategy;

    int num = rand() % 100;
    ctx.executeStrategy(&ctx, num);

    Strategy* randomStrategy = rand() % 2 ? &strategyA : &strategyB;
    ctx.setStrategy(&ctx, randomStrategy);
    ctx.executeStrategy(&ctx, num);

    return 0;
}