#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

Strategy strategies[] = { { strategyA }, { strategyB } };

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int strategyIndex) {
    context->strategy = &strategies[strategyIndex];
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));
    Context context;

    // Randomly select a strategy
    int strategyIndex = rand() % 2;
    setStrategy(&context, strategyIndex);

    int value = rand() % 100;
    executeStrategy(&context, value);

    return 0;
}