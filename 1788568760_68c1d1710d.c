#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    Strategy* strategies[] = {strategyA, strategyB};
    int strategyIndex = rand() % 2;

    Context context;
    setStrategy(&context, (Strategy*)strategies[strategyIndex]);

    executeStrategy(&context, singleton->value);

    return 0;
}