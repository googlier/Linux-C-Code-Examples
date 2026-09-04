#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Executing strategy B: %d\n", x + 10);
}

void strategyC(int x) {
    printf("Executing strategy C: %d\n", x * x);
}

Strategy strategies[] = { {strategyA}, {strategyB}, {strategyC} };

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, int strategyIndex) {
    context->strategy = &strategies[strategyIndex];
}

void executeStrategy(Context *context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(0));
    Context context;

    int strategyIndex = rand() % 3;
    setStrategy(&context, strategyIndex);

    int value = rand() % 100;
    executeStrategy(&context, value);

    return 0;
}