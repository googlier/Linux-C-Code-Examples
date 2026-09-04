#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Define the strategy interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Implement concrete strategies
void strategyA(int num) {
    printf("Executing strategy A: %d\n", num * num);
}

void strategyB(int num) {
    printf("Executing strategy B: %d\n", num + num);
}

// Define the context which uses a strategy
typedef struct {
    Strategy* strategy;
} Context;

void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void execute_strategy(Context* context, int num) {
    context->strategy->execute(num);
}

int main() {
    srand(time(NULL));
    int num = rand() % 10 + 1; // Generate a random number between 1 and 10

    Context context;
    Strategy strategies[2] = { {strategyA}, {strategyB} };

    // Randomly select a strategy
    int strategy_index = rand() % 2;
    set_strategy(&context, &strategies[strategy_index]);

    execute_strategy(&context, num);

    return 0;
}