#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void StrategyA(void) {
    printf("Executing Strategy A\n");
}

void StrategyB(void) {
    printf("Executing Strategy B\n");
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void ContextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void ContextExecute(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));
    Strategy strategies[] = { {StrategyA}, {StrategyB} };
    Context context;

    // Randomly choose a strategy
    int randomIndex = rand() % 2;
    ContextSetStrategy(&context, &strategies[randomIndex]);

    // Execute the strategy
    ContextExecute(&context);

    return 0;
}