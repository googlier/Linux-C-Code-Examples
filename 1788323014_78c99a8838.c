#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Define an interface for the strategy
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Define concrete strategies
void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

void strategyC(int num) {
    printf("Strategy C: %d / 3 = %.2f\n", num, (float)num / 3);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int num) {
    context->strategy->execute(num);
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy *strategies[3] = {strategyA, strategyB, strategyC};
    int randomIndex = rand() % 3;

    setStrategy(&context, strategies[randomIndex]);
    executeStrategy(&context, 10);

    return 0;
}