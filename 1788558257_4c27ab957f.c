#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand();
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B: %d\n", data);
}

// Context Class
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy) {
        context->strategy->execute(data);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};

    Context context;
    setStrategy(&context, &strategyAInstance);
    executeStrategy(&context, singletonInstance->data);

    setStrategy(&context, &strategyBInstance);
    executeStrategy(&context, singletonInstance->data);

    return 0;
}