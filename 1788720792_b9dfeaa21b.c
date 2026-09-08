#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

void strategyC(void) {
    printf("Executing Strategy C\n");
}

Strategy strategies[] = {strategyA, strategyB, strategyC};

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, int strategyIndex) {
    context->strategy = &strategies[strategyIndex];
}

void contextExecute(Context* context) {
    context->strategy->execute();
}

int main(void) {
    srand(time(NULL));
    Context context;

    int randomStrategyIndex = rand() % 3;
    contextSetStrategy(&context, randomStrategyIndex);

    printf("Selected Strategy: ");
    contextExecute(&context);

    return 0;
}