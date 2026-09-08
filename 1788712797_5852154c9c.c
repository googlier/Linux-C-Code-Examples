#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_MAX 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < INSTANCE_MAX) {
        instance.value = rand() % 100;
        instanceCount++;
    }

    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategy1(void) {
    printf("Executing Strategy 1\n");
}

void strategy2(void) {
    printf("Executing Strategy 2\n");
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategies[2] = { strategy1, strategy2 };
    Context context;

    for (int i = 0; i < 5; i++) {
        setStrategy(&context, strategies[rand() % 2]);
        executeStrategy(&context);
    }

    return 0;
}