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
    Strategy strategy;
} Context;

void setStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy.execute();
}

int main() {
    srand(time(NULL));
    Context context;

    // Randomly select strategy
    if (rand() % 2 == 0) {
        setStrategy(&context, (Strategy){strategyA});
    } else {
        setStrategy(&context, (Strategy){strategyB});
    }

    executeStrategy(&context);

    return 0;
}