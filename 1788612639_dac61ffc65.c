#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategyAObj = {strategyA};
    Strategy strategyBObj = {strategyB};

    Context context;
    setStrategy(&context, &strategyAObj);
    executeStrategy(&context, singleton->value);

    setStrategy(&context, &strategyBObj);
    executeStrategy(&context, singleton->value);

    return 0;
}