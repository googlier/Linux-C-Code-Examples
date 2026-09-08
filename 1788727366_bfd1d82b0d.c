#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

void strategyC(int value) {
    printf("Executing strategy C with value: %d\n", value);
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton *singleton = getInstance(42);
    printf("Singleton value: %d\n", singleton->value);

    // Strategy
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 3;
    switch (choice) {
        case 0:
            strategy->execute = strategyA;
            break;
        case 1:
            strategy->execute = strategyB;
            break;
        case 2:
            strategy->execute = strategyC;
            break;
    }

    // Context
    Context *context = (Context*)malloc(sizeof(Context));
    setStrategy(context, strategy);

    executeStrategy(context, singleton->value);

    free(singleton);
    free(strategy);
    free(context);

    return 0;
}