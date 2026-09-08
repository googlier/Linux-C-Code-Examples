#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Executing strategy B: %d\n", x + 5);
}

void strategyC(int x) {
    printf("Executing strategy C: %d\n", x - 3);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int x) {
    if (context->strategy != NULL) {
        context->strategy->execute(x);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy strategies[3] = {strategyA, strategyB, strategyC};

    int input = rand() % 100;

    int randomStrategyIndex = rand() % 3;
    setStrategy(&context, strategies + randomStrategyIndex);

    executeStrategy(&context, input);

    return 0;
}