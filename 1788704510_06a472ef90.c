#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete Strategy A
void strategyAExecute(int data) {
    printf("Processing data with Strategy A: %d\n", data);
}

Strategy strategyA = {strategyAExecute};

// Concrete Strategy B
void strategyBExecute(int data) {
    printf("Processing data with Strategy B: %d\n", data);
}

Strategy strategyB = {strategyBExecute};

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecute(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(NULL));
    Context context;
    contextSetStrategy(&context, rand() % 2 == 0 ? &strategyA : &strategyB);
    contextExecute(&context, 42);
    return 0;
}