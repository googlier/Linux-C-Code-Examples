#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance[instanceCount].data = rand() % 100;
        instanceCount++;
    }

    return &instance[0];
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(0));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Pattern
    Strategy* strategies[] = {strategyA, strategyB};
    int randomStrategy = rand() % 2;

    // Context Pattern
    Context context;
    setStrategy(&context, strategies[randomStrategy]);
    executeStrategy(&context);

    return 0;
}