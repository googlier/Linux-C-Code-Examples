#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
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
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int strategyId) {
    context->strategy = &strategies[strategyId];
}

void executeStrategy(Context* context) {
    if (context->strategy) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Context context;
    setStrategy(&context, rand() % 2);
    executeStrategy(&context);

    return 0;
}