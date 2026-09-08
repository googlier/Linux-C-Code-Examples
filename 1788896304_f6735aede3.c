#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy Strategy;
typedef void (*StrategyFunction)(int);

struct Strategy {
    StrategyFunction func;
    int param;
};

void strategyA(int param) {
    printf("Strategy A: %d\n", param * 2);
}

void strategyB(int param) {
    printf("Strategy B: %d\n", param + 10);
}

// Context Design Pattern
typedef struct Context Context;
struct Context {
    Strategy* strategy;
};

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->func(context->strategy->param);
    }
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategyA = {strategyA, data};
    Strategy strategyB = {strategyB, data};

    Context context;
    setStrategy(&context, &strategyA);
    executeStrategy(&context);

    setStrategy(&context, &strategyB);
    executeStrategy(&context);

    return 0;
}