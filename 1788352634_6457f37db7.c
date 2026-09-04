#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;
    if (created < MAX_INSTANCE) {
        instance.data = rand() % 100;
        created++;
    }
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing strategy 1\n");
}

void strategy2() {
    printf("Executing strategy 2\n");
}

void strategy3() {
    printf("Executing strategy 3\n");
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        (context->strategy->execute)();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    Strategy* strategies[] = {strategy1, strategy2, strategy3};
    int strategyIndex = rand() % 3;

    Context context;
    setStrategy(&context, strategies[strategyIndex]);

    printf("Executing random strategy:\n");
    executeStrategy(&context);

    return 0;
}