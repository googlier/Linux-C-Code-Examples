#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Initialize with a random value
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void StrategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Context using Strategy
typedef struct Context {
    Strategy* strategy;
} Context;

void ContextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void ContextExecuteStrategy(Context* context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));

    // Singleton usage
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Strategy usage
    Strategy strategies[2] = { {StrategyA}, {StrategyB} };
    Context context;
    ContextSetStrategy(&context, &strategies[rand() % 2]); // Randomly select strategy
    ContextExecuteStrategy(&context, singleton->value);

    return 0;
}