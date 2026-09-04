#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

typedef struct Context {
    Strategy *strategy;
} Context;

void strategyA(Context *context) {
    printf("Strategy A: Executed\n");
}

void strategyB(Context *context) {
    printf("Strategy B: Executed\n");
}

void contextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void contextExecute(Context *context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[2] = { {strategyA}, {strategyB} };
    Context context;
    contextSetStrategy(&context, strategies[rand() % 2]);

    printf("Executing Strategy:\n");
    contextExecute(&context);

    return 0;
}