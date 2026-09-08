#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* instance = getInstance();
    instance->data = rand() % 100;
    printf("Singleton Data: %d\n", instance->data);

    // Strategy and Context Usage
    Context context;
    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};

    if (rand() % 2 == 0) {
        setStrategy(&context, &strategyAInstance);
    } else {
        setStrategy(&context, &strategyBInstance);
    }

    executeStrategy(&context, instance->data);

    return 0;
}