#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing Strategy A: %d\n", x * x);
}

void strategyB(int x) {
    printf("Executing Strategy B: %d\n", x + 10);
}

void strategyC(int x) {
    printf("Executing Strategy C: %d\n", x / 2);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy strategies[3] = {strategyA, strategyB, strategyC};
    int randomStrategy = rand() % 3;

    setStrategy(&context, strategies[randomStrategy]);
    executeStrategy(&context, 10);

    return 0;
}