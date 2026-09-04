#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

void strategyC(int data) {
    printf("Executing strategy C with data: %d\n", data);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void Context_setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void Context_execute(Context *context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    }
}

// Main function
int main() {
    srand(time(NULL));
    Context context;
    Strategy strategies[3] = {strategyA, strategyB, strategyC};

    int randomStrategy = rand() % 3;
    Context_setStrategy(&context, &strategies[randomStrategy]);

    int data = 42;
    Context_execute(&context, data);

    return 0;
}