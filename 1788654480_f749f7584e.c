#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
        instance->instance = instance;
    } else {
        instance->data = newData;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*operation)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data * data * data);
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
    context->strategy->operation(context->data);
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Singleton* singletonInstance = getInstance(randomData);
    printf("Singleton Data: %d\n", singletonInstance->data);

    Strategy strategy;
    if (rand() % 2 == 0) {
        strategy.operation = strategyA;
    } else {
        strategy.operation = strategyB;
    }

    Context context;
    context.data = randomData;
    setStrategy(&context, &strategy);
    executeStrategy(&context);

    return 0;
}