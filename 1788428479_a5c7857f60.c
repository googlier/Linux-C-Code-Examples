#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

// Context Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    Strategy strategy;
    if (rand() % 2 == 0) {
        strategy.execute = strategyA;
    } else {
        strategy.execute = strategyB;
    }

    Context context;
    setStrategy(&context, &strategy);

    executeStrategy(&context, instance->data);

    return 0;
}