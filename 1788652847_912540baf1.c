#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context Class
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy();
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    instance->value = rand() % 100;

    Context context;
    int choice = rand() % 2;

    if (choice == 0) {
        setStrategy(&context, strategyA);
    } else {
        setStrategy(&context, strategyB);
    }

    executeStrategy(&context);

    printf("Singleton Value: %d\n", instance->value);

    return 0;
}