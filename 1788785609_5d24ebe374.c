#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * x;
}

int strategyB(int x) {
    return x * x * x;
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

    Strategy strategies[2] = { { strategyA }, { strategyB } };
    Context context;

    int choice = rand() % 2;
    setStrategy(&context, &strategies[choice]);

    int num = rand() % 10;
    printf("Result: %d\n", executeStrategy(&context, num));

    return 0;
}