#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct Factory {
    Singleton* (*createInstance)();
} Factory;

void setFactory(Factory* factory, Singleton* (*createInstance)()) {
    factory->createInstance = createInstance;
}

Singleton* factoryCreateInstance() {
    return getInstance();
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    }
}

int main() {
    srand(time(NULL));

    Factory factory;
    setFactory(&factory, factoryCreateInstance);

    Singleton* singleton = factory.createInstance();
    singleton->data = rand() % 100;

    Strategy strategies[] = {strategyA, strategyB};
    int strategyIndex = rand() % 2;

    Context context;
    setStrategy(&context, strategies[strategyIndex]);

    executeStrategy(&context, singleton->data);

    return 0;
}