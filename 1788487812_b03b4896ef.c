#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

// Concrete strategy 1
int strategy1(int x) {
    return x * x;
}

// Concrete strategy 2
int strategy2(int x) {
    return x + 5;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

// Set strategy in context
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute strategy
int executeStrategy(Context* context, int value) {
    return context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    // Create strategies
    Strategy strategy1 = {strategy1};
    Strategy strategy2 = {strategy2};

    // Create context
    Context context;

    // Randomly choose a strategy
    if (rand() % 2 == 0) {
        setStrategy(&context, &strategy1);
    } else {
        setStrategy(&context, &strategy2);
    }

    // Execute strategy with random value
    int result = executeStrategy(&context, rand() % 100);

    printf("Result: %d\n", result);

    return 0;
}