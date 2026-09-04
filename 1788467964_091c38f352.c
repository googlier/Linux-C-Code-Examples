#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
    int data;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->data);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    Strategy* strategies[] = {strategyA, strategyB};
    int strategyIndex = rand() % 2;

    Context context;
    context.data = singleton->data;
    setStrategy(&context, strategies[strategyIndex]);

    executeStrategy(&context);

    free(singleton);

    return 0;
}