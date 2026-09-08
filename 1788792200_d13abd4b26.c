#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Strategy interface
typedef void (*Strategy)();

// Concrete strategy A
void StrategyA() {
    printf("Using Strategy A\n");
}

// Concrete strategy B
void StrategyB() {
    printf("Using Strategy B\n");
}

// Context struct to hold the strategy
typedef struct {
    Strategy strategy;
} Context;

// Function to execute the strategy
void ExecuteStrategy(Context* context) {
    if (context != NULL && context->strategy != NULL) {
        context->strategy();
    }
}

int main() {
    srand(time(NULL));
    Context context;

    // Randomly select a strategy
    if (rand() % 2 == 0) {
        context.strategy = StrategyA;
    } else {
        context.strategy = StrategyB;
    }

    // Execute the selected strategy
    ExecuteStrategy(&context);

    return 0;
}