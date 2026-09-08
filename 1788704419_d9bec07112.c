#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A with value: %d\n", x);
}

void strategyB(int x) {
    printf("Executing strategy B with value: %d\n", x);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Strategy strategies[2];
    strategies[0].execute = strategyA;
    strategies[1].execute = strategyB;

    Context context;
    setStrategy(&context, &strategies[rand() % 2]);

    executeStrategy(&context, 42);

    return 0;
}