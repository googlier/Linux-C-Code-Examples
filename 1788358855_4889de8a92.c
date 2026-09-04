#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton* singleton = getInstance();
    printf("Strategy A: Value = %d\n", singleton->value);
}

void strategyB() {
    Singleton* singleton = getInstance();
    printf("Strategy B: Value = %d\n", singleton->value * 2);
}

void strategyC() {
    Singleton* singleton = getInstance();
    printf("Strategy C: Value = %d\n", singleton->value + 50);
}

// Context Design Pattern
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

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = {strategyA, strategyB, strategyC};
    int randomStrategy = rand() % 3;

    Context context;
    setStrategy(&context, strategies[randomStrategy]);
    executeStrategy(&context);

    return 0;
}