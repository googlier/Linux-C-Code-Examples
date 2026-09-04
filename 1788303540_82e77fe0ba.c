#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct {
    void (*execute)(void);
} Strategy;

// Concrete strategy 1
void strategy1Execute(void) {
    printf("Executing strategy 1\n");
}

Strategy strategy1 = {strategy1Execute};

// Concrete strategy 2
void strategy2Execute(void) {
    printf("Executing strategy 2\n");
}

Strategy strategy2 = {strategy2Execute};

// Context
typedef struct {
    Strategy *strategy;
} Context;

void contextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void contextExecuteStrategy(Context *context) {
    if (context->strategy) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));
    Context context;

    // Randomly select a strategy
    int strategyIndex = rand() % 2;

    if (strategyIndex == 0) {
        contextSetStrategy(&context, &strategy1);
    } else {
        contextSetStrategy(&context, &strategy2);
    }

    // Execute the selected strategy
    contextExecuteStrategy(&context);

    return 0;
}