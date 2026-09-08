#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing Strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Executing Strategy B: %d\n", x);
}

void strategyC(int x) {
    printf("Executing Strategy C: %d\n", x);
}

// Context
typedef struct Context {
    Strategy strategy;
} Context;

void contextSetStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

void contextExecute(Context *context, int x) {
    context->strategy.execute(x);
}

int main() {
    srand(time(0));
    Context context;
    
    Strategy strategies[3] = {strategyA, strategyB, strategyC};
    int randomStrategyIndex = rand() % 3;
    
    contextSetStrategy(&context, strategies[randomStrategyIndex]);
    
    contextExecute(&context, 42);
    
    return 0;
}