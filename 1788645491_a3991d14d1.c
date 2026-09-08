#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern Interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete Strategy 1
void StrategyA(int x) {
    printf("Executing Strategy A with value: %d\n", x);
}

// Concrete Strategy 2
void StrategyB(int x) {
    printf("Executing Strategy B with value: %d\n", x);
}

// Context that uses a Strategy
typedef struct Context {
    Strategy* strategy;
} Context;

// Set Strategy in Context
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute Strategy in Context
void executeStrategy(Context* context, int x) {
    if (context->strategy != NULL) {
        context->strategy->execute(x);
    } else {
        printf("No strategy set!\n");
    }
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy strategies[2] = {StrategyA, StrategyB};

    int choice = rand() % 2;
    setStrategy(&context, strategies + choice);

    executeStrategy(&context, 10);

    return 0;
}