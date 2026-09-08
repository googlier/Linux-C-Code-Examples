#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy A
typedef struct ConcreteStrategyA {
    Strategy base;
} ConcreteStrategyA;

void concreteStrategyA_execute(Strategy *s, int data) {
    printf("Executing strategy A with data: %d\n", data);
}

// Concrete strategy B
typedef struct ConcreteStrategyB {
    Strategy base;
} ConcreteStrategyB;

void concreteStrategyB_execute(Strategy *s, int data) {
    printf("Executing strategy B with data: %d\n", data);
}

// Context that uses a strategy
typedef struct Context {
    Strategy *strategy;
} Context;

void context_setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void context_executeStrategy(Context *context, int data) {
    if (context->strategy) {
        context->strategy->execute(context->strategy, data);
    }
}

int main() {
    srand(time(NULL));
    Context context;
    ConcreteStrategyA strategyA;
    ConcreteStrategyB strategyB;

    // Initialize strategy A
    strategyA.base.execute = concreteStrategyA_execute;

    // Initialize strategy B
    strategyB.base.execute = concreteStrategyB_execute;

    // Set random strategy
    if (rand() % 2 == 0) {
        context_setStrategy(&context, (Strategy *)&strategyA);
    } else {
        context_setStrategy(&context, (Strategy *)&strategyB);
    }

    // Execute strategy with random data
    int randomData = rand() % 100;
    context_executeStrategy(&context, randomData);

    return 0;
}