#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d * 3 = %d\n", value, value * 3);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int value) {
    if (context->strategy) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(0));
    int choice = rand() % 2;
    int value = rand() % 10;

    Context context;
    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    if (choice == 0) {
        setStrategy(&context, &strategyA);
    } else {
        setStrategy(&context, &strategyB);
    }

    executeStrategy(&context, value);

    return 0;
}