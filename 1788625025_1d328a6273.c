#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

Strategy* createStrategyA() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
    Singleton* singleton;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

void setSingleton(Context* context, Singleton* singleton) {
    context->singleton = singleton;
}

int getSingletonData(Context* context) {
    return context->singleton->data;
}

int main() {
    srand(time(0));
    int value = rand() % 100;
    Singleton* singleton = getInstance(value);
    Strategy* strategy = createStrategyA(); // Randomly choose strategy
    if (rand() % 2 == 0) {
        strategy = createStrategyB();
    }
    Context context;
    setStrategy(&context, strategy);
    setSingleton(&context, singleton);
    executeStrategy(&context, getSingletonData(&context));
    return 0;
}