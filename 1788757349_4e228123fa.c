#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

typedef struct {
    int value;
    Strategy* strategy;
} Context;

void strategyA(Context* context) {
    printf("Strategy A executed, value: %d\n", context->value);
}

void strategyB(Context* context) {
    printf("Strategy B executed, value: %d\n", context->value);
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(0));

    // Singleton Pattern Example
    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton data: %d\n", singleton->data);

    // Strategy Pattern Example
    Context context;
    context.value = rand() % 100;

    Strategy strategies[] = { { strategyA }, { strategyB } };
    int strategyIndex = rand() % MAX_INSTANCES;
    setStrategy(&context, &strategies[strategyIndex]);
    executeStrategy(&context);

    return 0;
}