#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1 executed with data: %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2 executed with data: %d\n", data * 3);
}

// Context
typedef struct context {
    Strategy* strategy;
    int data;
} Context;

void context_set_strategy(Context* ctx, Strategy* strat) {
    ctx->strategy = strat;
}

void context_execute(Context* ctx) {
    if (ctx->strategy) {
        ctx->strategy->execute(ctx->data);
    }
}

int main() {
    srand(time(NULL));
    Context ctx;
    ctx.data = rand() % 100;

    if (rand() % 2 == 0) {
        Strategy strat1 = {strategy1};
        context_set_strategy(&ctx, &strat1);
    } else {
        Strategy strat2 = {strategy2};
        context_set_strategy(&ctx, &strat2);
    }

    context_execute(&ctx);

    return 0;
}