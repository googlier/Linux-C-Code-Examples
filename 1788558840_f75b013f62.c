#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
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
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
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
    srand(time(0));

    // Create Singleton Instance
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Create Strategy
    Strategy* strategy = (rand() % 2) == 0 ? (Strategy*)&strategyA : (Strategy*)&strategyB;

    // Create Context and Set Strategy
    Context* context = (Context*)malloc(sizeof(Context));
    setStrategy(context, strategy);

    // Execute Strategy
    executeStrategy(context);

    // Free Memory
    free(context);

    return 0;
}