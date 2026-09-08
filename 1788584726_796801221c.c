#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getRandomValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.getRandomValue = (int (*)(int)) (void *)rand;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy Strategy;
typedef struct Context Context;

typedef void (*StrategyFunc)(Context*);

struct Strategy {
    StrategyFunc strategy;
};

struct Context {
    int data;
    Strategy* strategy;
};

void strategyA(Context* context) {
    context->data = context->data * 2;
}

void strategyB(Context* context) {
    context->data = context->data + 5;
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy) {
        context->strategy->strategy(context);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Random Value: %d\n", singleton->getRandomValue(0));

    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};

    Context context = {10, NULL};
    setStrategy(&context, &strategyAInstance);
    executeStrategy(&context);
    printf("After Strategy A: %d\n", context.data);

    setStrategy(&context, &strategyBInstance);
    executeStrategy(&context);
    printf("After Strategy B: %d\n", context.data);

    return 0;
}