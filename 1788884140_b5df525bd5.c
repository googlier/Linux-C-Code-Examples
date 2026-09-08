#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Concrete Strategy 1
typedef struct {
    Strategy strategy;
    void (*specificExecute)(int);
} ConcreteStrategyA;

void specificExecuteA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

ConcreteStrategyA strategyA = {
    {specificExecuteA},
    specificExecuteA
};

// Concrete Strategy 2
typedef struct {
    Strategy strategy;
    void (*specificExecute)(int);
} ConcreteStrategyB;

void specificExecuteB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

ConcreteStrategyB strategyB = {
    {specificExecuteB},
    specificExecuteB
};

// Context
typedef struct {
    Strategy* strategy;
} Context;

void Context_setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void Context_execute(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Context context;
    Strategy* strategy;

    int choice = rand() % 2;
    if (choice == 0) {
        strategy = (Strategy*)&strategyA;
    } else {
        strategy = (Strategy*)&strategyB;
    }

    Context_setStrategy(&context, strategy);
    Context_execute(&context, data);

    return 0;
}