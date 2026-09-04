#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize data with a random number between 0 and 99
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    if (instance != NULL) {
        free(instance);
    }
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton* instance = getInstance();
    printf("Strategy A: Data = %d\n", instance->data);
    freeInstance(instance);
}

void strategyB() {
    Singleton* instance = getInstance();
    printf("Strategy B: Data = %d\n", instance->data * 2);
    freeInstance(instance);
}

// Context to use different strategies
typedef struct {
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
    srand(time(0)); // Seed for random number generation
    Context context;
    Strategy* strategy = NULL;

    if (rand() % 2 == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    setStrategy(&context, strategy);
    executeStrategy(&context);

    if (strategy != NULL) {
        free(strategy);
    }

    return 0;
}