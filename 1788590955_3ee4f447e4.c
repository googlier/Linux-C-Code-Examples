#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->id = rand() % 100;
        instanceCount++;
    }

    return instance;
}

// Strategy Pattern
typedef struct {
    void (*operation)();
} Strategy;

typedef struct {
    Strategy strategy;
} Context;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = *strategy;
}

void executeStrategy(Context* context) {
    context->strategy.operation();
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Instance ID: %d\n", singletonInstance->id);

    // Strategy Pattern Usage
    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    Context context;
    setStrategy(&context, &strategyA);
    executeStrategy(&context);

    setStrategy(&context, &strategyB);
    executeStrategy(&context);

    return 0;
}