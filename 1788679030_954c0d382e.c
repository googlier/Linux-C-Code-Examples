#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete strategy 1
void StrategyA_execute(void) {
    printf("Executing Strategy A\n");
}

Strategy StrategyA = {StrategyA_execute};

// Concrete strategy 2
void StrategyB_execute(void) {
    printf("Executing Strategy B\n");
}

Strategy StrategyB = {StrategyB_execute};

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void Context_setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void Context_executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    Context context;
    context.strategy = &StrategyA;

    Context_executeStrategy(&context);

    int choice = rand() % 2;

    if (choice == 0) {
        context.strategy = &StrategyA;
    } else {
        context.strategy = &StrategyB;
    }

    Context_executeStrategy(&context);

    return 0;
}