#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

void strategyC(int data) {
    printf("Executing Strategy C with data: %d\n", data);
}

// Context Pattern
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

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Pattern
    Strategy* strategies[3] = {strategyA, strategyB, strategyC};
    int randomStrategyIndex = rand() % 3;
    Strategy* selectedStrategy = strategies[randomStrategyIndex];

    // Context Pattern
    Context context;
    setStrategy(&context, selectedStrategy);
    executeStrategy(&context, singleton->data);

    return 0;
}