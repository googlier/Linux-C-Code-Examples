#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * 2);
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecute(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getSingletonInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy strategyAObj = {strategyA};
    Strategy strategyBObj = {strategyB};

    Context context;
    contextExecute(&context, singleton->value);

    contextSetStrategy(&context, &strategyAObj);
    contextExecute(&context, singleton->value);

    contextSetStrategy(&context, &strategyBObj);
    contextExecute(&context, singleton->value);

    return 0;
}