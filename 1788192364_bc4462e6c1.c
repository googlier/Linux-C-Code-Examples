#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Pattern Implementation
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: %d * 2 = %d\n", data, data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d + 5 = %d\n", data, data + 5);
}

void strategyC(int data) {
    printf("Strategy C: %d / 3 = %d\n", data, data / 3);
}

// Context Pattern Implementation
typedef struct {
    Strategy strategy;
    int data;
} Context;

void setStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy(context->data);
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Context context;
    context.data = singleton->data;

    setStrategy(&context, strategyA);
    executeStrategy(&context);

    setStrategy(&context, strategyB);
    executeStrategy(&context);

    setStrategy(&context, strategyC);
    executeStrategy(&context);

    return 0;
}