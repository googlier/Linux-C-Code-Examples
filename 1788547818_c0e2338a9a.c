#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * 2);
}

// Context Pattern Implementation
typedef struct {
    Strategy* strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->value);
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    Context context;
    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    context.value = instance->value;

    setStrategy(&context, &strategyA);
    executeStrategy(&context);

    setStrategy(&context, &strategyB);
    executeStrategy(&context);

    return 0;
}