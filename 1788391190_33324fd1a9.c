#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Define concrete strategies
void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

void strategyC(int data) {
    printf("Executing strategy C with data: %d\n", data);
}

// Define the context
typedef struct Context {
    Strategy *strategy;
} Context;

// Set strategy in context
void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

// Execute strategy in context
void executeStrategy(Context *context, int data) {
    if (context->strategy) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    Context context;
    Strategy strategies[] = { {strategyA}, {strategyB}, {strategyC} };
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);
    int randomStrategyIndex = rand() % numStrategies;

    // Set a random strategy
    setStrategy(&context, &strategies[randomStrategyIndex]);

    // Execute the strategy with a random data
    executeStrategy(&context, 42);

    return 0;
}