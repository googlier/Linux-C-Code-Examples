#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecute(Context* context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    Context context;
    contextSetStrategy(&context, &strategyA);
    contextExecute(&context, singleton->value);

    contextSetStrategy(&context, &strategyB);
    contextExecute(&context, singleton->value);

    free(singleton);
    return 0;
}