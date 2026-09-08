#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete strategy 1
void strategy1Execute(void) {
    printf("Executing Strategy 1\n");
}

// Concrete strategy 2
void strategy2Execute(void) {
    printf("Executing Strategy 2\n");
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

// Set strategy
void contextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

// Execute strategy
void contextExecuteStrategy(Context *context) {
    if (context->strategy) {
        context->strategy->execute();
    }
}

int main(void) {
    srand(time(NULL));

    Context context;

    // Randomly choose strategy
    int choice = rand() % 2;
    if (choice == 0) {
        Strategy strategy1 = {strategy1Execute};
        contextSetStrategy(&context, &strategy1);
    } else {
        Strategy strategy2 = {strategy2Execute};
        contextSetStrategy(&context, &strategy2);
    }

    // Execute chosen strategy
    contextExecuteStrategy(&context);

    return 0;
}