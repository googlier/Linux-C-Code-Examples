#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete Strategy A
typedef struct ConcreteStrategyA {
    Strategy base;
} ConcreteStrategyA;

void concreteStrategyAExecute(Strategy* strategy, int data) {
    printf("Executing Strategy A: %d\n", data);
}

// Concrete Strategy B
typedef struct ConcreteStrategyB {
    Strategy base;
} ConcreteStrategyB;

void concreteStrategyBExecute(Strategy* strategy, int data) {
    printf("Executing Strategy B: %d\n", data);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecute(Context* context, int data) {
    if (context->strategy) {
        context->strategy->execute(context->strategy, data);
    }
}

// Factory
Strategy* strategyFactory(int choice) {
    if (choice == 0) {
        ConcreteStrategyA* strategy = (ConcreteStrategyA*)malloc(sizeof(ConcreteStrategyA));
        strategy->base.execute = (void (*)(Strategy*, int))concreteStrategyAExecute;
        return (Strategy*)strategy;
    } else if (choice == 1) {
        ConcreteStrategyB* strategy = (ConcreteStrategyB*)malloc(sizeof(ConcreteStrategyB));
        strategy->base.execute = (void (*)(Strategy*, int))concreteStrategyBExecute;
        return (Strategy*)strategy;
    }
    return NULL;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;
    Strategy* strategy = strategyFactory(choice);
    Context* context = (Context*)malloc(sizeof(Context));
    contextSetStrategy(context, strategy);

    int data = rand() % 100;
    contextExecute(context, data);

    free(strategy);
    free(context);

    return 0;
}