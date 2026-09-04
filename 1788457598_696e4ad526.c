#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_VALUE 100

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = rand() % MAX_VALUE;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d + 10 = %d\n", value, value + 10);
}

Strategy strategies[] = {strategyA, strategyB};

// Context Pattern
typedef struct Context {
    Strategy strategy;
    int value;
} Context;

void setStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy.execute(context->value);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Context context;
    context.value = singleton->value;

    int strategyIndex = rand() % 2;
    setStrategy(&context, strategies[strategyIndex]);

    executeStrategy(&context);

    return 0;
}