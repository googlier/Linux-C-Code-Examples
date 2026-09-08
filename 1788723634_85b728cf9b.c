#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete Strategy 1
void strategyA(void) {
    printf("Executing strategy A\n");
}

Strategy strategyAObj = {strategyA};

// Concrete Strategy 2
void strategyB(void) {
    printf("Executing strategy B\n");
}

Strategy strategyBObj = {strategyB};

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecute(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    Context context;

    int choice = rand() % 2;

    if (choice == 0) {
        contextSetStrategy(&context, &strategyAObj);
    } else {
        contextSetStrategy(&context, &strategyBObj);
    }

    contextExecute(&context);

    return 0;
}