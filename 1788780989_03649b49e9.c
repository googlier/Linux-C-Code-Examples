#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Executing strategy B: %d\n", x);
}

void strategyC(int x) {
    printf("Executing strategy C: %d\n", x);
}

// Context
typedef struct Context {
    Strategy *strategy;
    int data;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    if (context->strategy) {
        context->strategy->execute(context->data);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Context context;
    context.data = randomData;

    Strategy *strategies[] = {strategyA, strategyB, strategyC};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int randomIndex = rand() % numStrategies;
    setStrategy(&context, strategies[randomIndex]);

    executeStrategy(&context);

    return 0;
}