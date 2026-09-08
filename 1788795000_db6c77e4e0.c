#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete Strategy A
void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

// Concrete Strategy B
void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

// Context
typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(struct Context*, Strategy*);
    void (*executeStrategy)(struct Context*, int);
} Context;

// Set Strategy
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute Strategy
void executeStrategy(Context* context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

// Create Context
Context* createContext() {
    Context* context = (Context*)malloc(sizeof(Context));
    context->strategy = NULL;
    context->setStrategy = setStrategy;
    context->executeStrategy = executeStrategy;
    return context;
}

int main() {
    srand(time(0));
    Context* context = createContext();
    Strategy* strategies[] = {strategyA, strategyB};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);
    int randomIndex = rand() % numStrategies;
    Strategy* randomStrategy = strategies[randomIndex];
    context->setStrategy(context, randomStrategy);
    int data = rand() % 100;
    context->executeStrategy(context, data);
    free(context);
    return 0;
}