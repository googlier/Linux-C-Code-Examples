#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete Strategy A
void strategyAExecute(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

Strategy strategyA = {strategyAExecute};

// Concrete Strategy B
void strategyBExecute(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy strategyB = {strategyBExecute};

// Context
typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(struct Context*, Strategy*);
    void (*executeStrategy)(struct Context*, int);
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecuteStrategy(Context* context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

Context context = {NULL, contextSetStrategy, contextExecuteStrategy};

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    if (rand() % 2 == 0) {
        contextSetStrategy(&context, &strategyA);
    } else {
        contextSetStrategy(&context, &strategyB);
    }
    contextExecuteStrategy(&context, data);
    return 0;
}