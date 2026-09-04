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

typedef struct Context {
    Strategy* strategy;
} Context;

void strategyA(Context* context) {
    printf("Executing Strategy A with value: %d\n", getInstance()->value);
}

void strategyB(Context* context) {
    printf("Executing Strategy B with value: %d\n", getInstance()->value);
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context);
    }
}

int main() {
    srand(time(NULL));
    Context context;

    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    setStrategy(&context, &strategyA);
    executeStrategy(&context);

    setStrategy(&context, &strategyB);
    executeStrategy(&context);

    return 0;
}