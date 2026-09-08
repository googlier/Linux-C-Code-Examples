#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy A
typedef struct StrategyA {
    Strategy base;
    void (*execute)(int);
} StrategyA;

// Concrete strategy B
typedef struct StrategyB {
    Strategy base;
    void (*execute)(int);
} StrategyB;

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

// Strategy A implementation
void strategyA_execute(Strategy* self, int data) {
    printf("Strategy A processing: %d\n", data * 2);
}

// Strategy B implementation
void strategyB_execute(Strategy* self, int data) {
    printf("Strategy B processing: %d\n", data + 10);
}

// Create Strategy A
Strategy* createStrategyA() {
    StrategyA* strategy = (StrategyA*)malloc(sizeof(StrategyA));
    strategy->base.execute = (void (*)(Strategy*, int))strategyA_execute;
    return (Strategy*)strategy;
}

// Create Strategy B
Strategy* createStrategyB() {
    StrategyB* strategy = (StrategyB*)malloc(sizeof(StrategyB));
    strategy->base.execute = (void (*)(Strategy*, int))strategyB_execute;
    return (Strategy*)strategy;
}

// Create Context
Context* createContext(Strategy* strategy) {
    Context* context = (Context*)malloc(sizeof(Context));
    context->strategy = strategy;
    return context;
}

// Set strategy in Context
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute strategy in Context
void executeStrategy(Context* context, int data) {
    context->strategy->execute(context->strategy, data);
}

int main() {
    srand(time(NULL));
    Context* context;
    Strategy* strategy;

    int choice = rand() % 2;
    if (choice == 0) {
        strategy = createStrategyA();
    } else {
        strategy = createStrategyB();
    }

    context = createContext(strategy);
    executeStrategy(context, rand() % MAX);

    free(context->strategy);
    free(context);

    return 0;
}