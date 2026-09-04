#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

static int instance_count = 0;

void* SingletonGetInstance() {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        return (void*)1;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*operation)();
} Strategy;

void OperationA() {
    printf("Executing Operation A\n");
}

void OperationB() {
    printf("Executing Operation B\n");
}

Strategy strategyA = {OperationA};
Strategy strategyB = {OperationB};

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)();
} StrategyFactory;

Strategy* CreateStrategyA() {
    return &strategyA;
}

Strategy* CreateStrategyB() {
    return &strategyB;
}

StrategyFactory factoryA = {CreateStrategyA};
StrategyFactory factoryB = {CreateStrategyB};

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void ContextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void ContextExecuteStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->operation();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    StrategyFactory* factory = (rand() % 2 == 0) ? &factoryA : &factoryB;
    Strategy* strategy = factory->createStrategy();

    Context context;
    ContextSetStrategy(&context, strategy);
    ContextExecuteStrategy(&context);

    return 0;
}