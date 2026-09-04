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
    printf("Executing Strategy A: %d\n", value * value);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value + value);
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
    int value;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy->execute(context->value);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance(42);
    printf("Singleton Value: %d\n", singleton->value);

    Strategy *strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;

    Context context;
    context.value = 10;
    setStrategy(&context, strategy);
    executeStrategy(&context);

    free(singleton);
    return 0;
}