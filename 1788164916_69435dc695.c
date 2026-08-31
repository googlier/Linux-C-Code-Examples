#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    }
}

int main() {
    srand(time(NULL));

    Singleton *singletonInstance = getInstance(rand() % 100);
    printf("Singleton Data: %d\n", singletonInstance->data);

    Strategy *strategy = (rand() % 2 == 0) ? (Strategy*)strategyA : (Strategy*)strategyB;
    Context context;
    setStrategy(&context, strategy);

    executeStrategy(&context, singletonInstance->data);

    free(singletonInstance);
    return 0;
}