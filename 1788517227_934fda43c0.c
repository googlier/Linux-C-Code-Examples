#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy A
void strategyAExecute(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

Strategy strategyA = {strategyAExecute};

// Concrete strategy B
void strategyBExecute(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

Strategy strategyB = {strategyBExecute};

// Context that uses a strategy
typedef struct Context {
    Strategy *strategy;
} Context;

void contextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void contextExecute(Context *context, int value) {
    if (context->strategy) {
        context->strategy->execute(value);
    }
}

int main() {
    Context context;
    srand(time(NULL));

    // Randomly select a strategy
    if (rand() % 2 == 0) {
        contextSetStrategy(&context, &strategyA);
    } else {
        contextSetStrategy(&context, &strategyB);
    }

    // Execute the strategy with a random value
    contextExecute(&context, rand() % 100);

    return 0;
}