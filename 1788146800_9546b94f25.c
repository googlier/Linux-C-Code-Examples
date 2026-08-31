#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * 2;
}

int strategyB(int x) {
    return x + 10;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int x) {
    return context->strategy->execute(x);
}

int main() {
    srand(time(NULL));
    Context context;

    Strategy* strategies[] = { &strategyA, &strategyB };
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int x = rand() % 100;

    int choice = rand() % numStrategies;
    setStrategy(&context, strategies[choice]);

    int result = executeStrategy(&context, x);

    printf("Random number: %d\n", x);
    printf("Result using strategy %d: %d\n", choice, result);

    return 0;
}