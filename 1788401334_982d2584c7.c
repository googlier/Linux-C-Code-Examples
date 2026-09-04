#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(0));
    Context context;

    // Randomly choose a strategy
    if (rand() % 2 == 0) {
        Strategy strategyA = { strategyA };
        setStrategy(&context, &strategyA);
    } else {
        Strategy strategyB = { strategyB };
        setStrategy(&context, &strategyB);
    }

    // Execute the chosen strategy
    executeStrategy(&context);

    return 0;
}