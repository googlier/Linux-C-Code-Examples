#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: Value doubled = %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: Value tripled = %d\n", value * 3);
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->value);
}

int main() {
    srand(time(0));

    Context context;
    context.value = getInstance()->value;

    Strategy* strategies[] = {strategyA, strategyB};
    int choice = rand() % 2;

    setStrategy(&context, strategies[choice]);
    executeStrategy(&context);

    return 0;
}