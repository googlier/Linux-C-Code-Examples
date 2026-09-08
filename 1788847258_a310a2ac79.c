#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Executing Strategy A: %d\n", num * num);
}

void strategyB(int num) {
    printf("Executing Strategy B: %d\n", num + 10);
}

// Context
typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(struct Context*, Strategy*);
    void (*runStrategy)(struct Context*, int);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void runStrategy(Context* context, int num) {
    if (context->strategy != NULL) {
        context->strategy->execute(num);
    }
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy strategies[2] = { {strategyA}, {strategyB} };

    context.setStrategy = setStrategy;
    context.runStrategy = runStrategy;

    int choice = rand() % 2;
    context.setStrategy(&context, &strategies[choice]);

    int num = rand() % 100;
    context.runStrategy(&context, num);

    return 0;
}