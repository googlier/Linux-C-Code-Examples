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
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Context
typedef struct {
    Strategy strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy(context->value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Context context;
    context.value = singleton->value;

    setStrategy(&context, strategyA);
    executeStrategy(&context);

    setStrategy(&context, strategyB);
    executeStrategy(&context);

    return 0;
}