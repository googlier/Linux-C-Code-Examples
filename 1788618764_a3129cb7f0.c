#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instanceCount;
    void (*operation)();
} Singleton;

Singleton* getInstance(void) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instanceCount = 0;
        instance->operation = NULL;
    }
    return instance;
}

void performOperation(void) {
    printf("Performing operation...\n");
}

// Strategy Design Pattern
typedef struct {
    void (*algorithm)();
} Strategy;

void strategyA(void) {
    printf("Strategy A executed\n");
}

void strategyB(void) {
    printf("Strategy B executed\n");
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->algorithm();
    }
}

int main(void) {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    if (singleton->instanceCount == 0) {
        singleton->operation = performOperation;
        singleton->instanceCount++;
    }

    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;

    Context context;
    setStrategy(&context, strategy);

    executeStrategy(&context);

    return 0;
}