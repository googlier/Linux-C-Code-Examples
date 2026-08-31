#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct strategy {
    void (*execute)();
} strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

// Context
typedef struct context {
    strategy* strategy;
} context;

void set_strategy(context* ctx, strategy* strat) {
    ctx->strategy = strat;
}

void execute_strategy(context* ctx) {
    if (ctx->strategy) {
        ctx->strategy->execute();
    }
}

int main() {
    srand(time(0));
    context ctx;
    strategy strategies[] = { {strategy1}, {strategy2} };
    int random_index = rand() % 2;

    set_strategy(&ctx, &strategies[random_index]);
    execute_strategy(&ctx);

    return 0;
}