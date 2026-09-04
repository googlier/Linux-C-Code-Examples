#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    Strategy* strategy = (rand() % 2 == 0) ? &strategyA : &strategyB;

    Context context;
    setStrategy(&context, strategy);

    executeStrategy(&context);

    printf("Singleton value: %d\n", singleton->value);

    return 0;
}