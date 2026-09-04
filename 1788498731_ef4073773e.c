#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void strategyC() {
    printf("Executing Strategy C\n");
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;

    Context context;
    context.strategy = NULL;

    switch (choice) {
        case 1:
            context.strategy = (Strategy*)malloc(sizeof(Strategy));
            context.strategy->execute = strategyA;
            break;
        case 2:
            context.strategy = (Strategy*)malloc(sizeof(Strategy));
            context.strategy->execute = strategyB;
            break;
        case 3:
            context.strategy = (Strategy*)malloc(sizeof(Strategy));
            context.strategy->execute = strategyC;
            break;
    }

    executeStrategy(&context);

    free(context.strategy);

    return 0;
}