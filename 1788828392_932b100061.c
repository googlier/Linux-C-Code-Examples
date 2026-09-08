#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value + 10);
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    // Singleton
    Singleton* singleton = getInstance();
    singleton->value = randomValue;

    // Strategy
    Strategy* strategy;
    if (randomValue % 2 == 0) {
        strategy = &strategy1;
    } else {
        strategy = &strategy2;
    }

    // Context
    Context context;
    setStrategy(&context, strategy);
    executeStrategy(&context, singleton->value);

    return 0;
}