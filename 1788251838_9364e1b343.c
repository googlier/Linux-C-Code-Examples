#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int value) {
    return value * 2;
}

int strategyB(int value) {
    return value + 10;
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->value = context->strategy->execute(context->value);
}

int main() {
    srand(time(NULL));

    Context context;
    context.value = rand() % 100;

    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};

    setStrategy(&context, &strategyAInstance);
    executeStrategy(&context);
    printf("Value after Strategy A: %d\n", context.value);

    setStrategy(&context, &strategyBInstance);
    executeStrategy(&context);
    printf("Value after Strategy B: %d\n", context.value);

    printf("Singleton Value: %d\n", getInstance()->value);

    return 0;
}