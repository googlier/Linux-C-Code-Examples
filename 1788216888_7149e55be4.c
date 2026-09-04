#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void Strategy1(int num) {
    printf("Executing strategy 1: %d\n", num * num);
}

void Strategy2(int num) {
    printf("Executing strategy 2: %d\n", num + 10);
}

Strategy strategies[] = {Strategy1, Strategy2};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void ContextSetStrategy(Context* ctx, int strategyIndex) {
    ctx->strategy = strategies[strategyIndex];
}

void ContextExecute(Context* ctx, int num) {
    ctx->strategy->execute(num);
}

int main() {
    srand(time(0));
    Context ctx;
    int strategyIndex = rand() % strategyCount;
    ContextSetStrategy(&ctx, strategyIndex);
    int number = rand() % 100;
    ContextExecute(&ctx, number);
    return 0;
}