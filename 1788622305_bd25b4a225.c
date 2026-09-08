#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand();
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Strategy strategyArray[] = {strategyA, strategyB};
    Context context;

    for (int i = 0; i < 5; i++) {
        int strategyIndex = rand() % 2;
        setStrategy(&context, &strategyArray[strategyIndex]);
        executeStrategy(&context, singletonInstance->data);
    }

    return 0;
}