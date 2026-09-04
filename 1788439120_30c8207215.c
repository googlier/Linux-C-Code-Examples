#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void StrategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

void StrategyC(int data) {
    printf("Executing Strategy C with data: %d\n", data);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void ContextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void ContextExecute(Context *context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    }
}

// Random Strategy Selector
Strategy* SelectRandomStrategy() {
    srand(time(NULL));
    int choice = rand() % 3;
    if (choice == 0) {
        return (Strategy*)&StrategyA;
    } else if (choice == 1) {
        return (Strategy*)&StrategyB;
    } else {
        return (Strategy*)&StrategyC;
    }
}

int main() {
    Context context;
    Strategy* strategy = SelectRandomStrategy();
    ContextSetStrategy(&context, strategy);
    ContextExecute(&context, 42);
    return 0;
}