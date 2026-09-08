#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern implementation

typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Context pattern implementation

typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int index) {
    context->strategy = &strategies[index];
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));
    Context context;

    int choice = rand() % 2; // Randomly choose between 0 and 1

    setStrategy(&context, choice);
    executeStrategy(&context);

    return 0;
}