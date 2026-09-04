#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

// Context Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int strategyIndex) {
    context->strategy = &strategies[strategyIndex];
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));

    Context context;
    int strategyIndex = rand() % 2;
    setStrategy(&context, strategyIndex);
    executeStrategy(&context);

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    return 0;
}