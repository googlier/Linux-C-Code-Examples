#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct Factory {
    Singleton* (*createSingleton)();
} Factory;

Factory factory = {getInstance};

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Context Pattern
typedef struct Context {
    Strategy strategy;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    if (context->strategy != NULL) {
        context->strategy(value);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = factory.createSingleton();
    printf("Singleton Value: %d\n", singleton->value);

    Context context;
    setStrategy(&context, strategyA);
    executeStrategy(&context, singleton->value);

    setStrategy(&context, strategyB);
    executeStrategy(&context, singleton->value);

    return 0;
}