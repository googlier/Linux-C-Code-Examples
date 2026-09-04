#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

// Context Design Pattern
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

    Singleton* singletonInstance = getInstance();
    singletonInstance->data = randomValue;

    Strategy strategies[2] = { {strategyA}, {strategyB} };
    Context context;

    setStrategy(&context, &strategies[rand() % 2]);
    executeStrategy(&context, singletonInstance->data);

    return 0;
}