#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete Strategy 1
typedef struct ConcreteStrategyA {
    Strategy base;
} ConcreteStrategyA;

void executeA(void) {
    printf("Executing Strategy A\n");
}

ConcreteStrategyA* createConcreteStrategyA(void) {
    ConcreteStrategyA* strategy = (ConcreteStrategyA*)malloc(sizeof(ConcreteStrategyA));
    strategy->base.execute = executeA;
    return strategy;
}

// Concrete Strategy 2
typedef struct ConcreteStrategyB {
    Strategy base;
} ConcreteStrategyB;

void executeB(void) {
    printf("Executing Strategy B\n");
}

ConcreteStrategyB* createConcreteStrategyB(void) {
    ConcreteStrategyB* strategy = (ConcreteStrategyB*)malloc(sizeof(ConcreteStrategyB));
    strategy->base.execute = executeB;
    return strategy;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

// Factory
Strategy* createStrategy(int type) {
    if (type == 1) {
        return (Strategy*)createConcreteStrategyA();
    } else if (type == 2) {
        return (Strategy*)createConcreteStrategyB();
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;

    Strategy* strategy = createStrategy(type);
    Context context;
    setStrategy(&context, strategy);

    executeStrategy(&context);

    if (strategy != NULL) {
        if (type == 1) {
            ConcreteStrategyA* concreteStrategyA = (ConcreteStrategyA*)strategy;
            free(concreteStrategyA);
        } else if (type == 2) {
            ConcreteStrategyB* concreteStrategyB = (ConcreteStrategyB*)strategy;
            free(concreteStrategyB);
        }
        free(strategy);
    }

    return 0;
}