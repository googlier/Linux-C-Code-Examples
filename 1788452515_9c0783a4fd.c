#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Executing Strategy B: %d\n", data + 10);
}

// Context for Strategy
typedef struct {
    Strategy strategy;
    int data;
} Context;

void setStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy.execute(context->data);
}

int main() {
    srand(time(0));

    // Singleton
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy
    Context context;
    context.data = rand() % 100;

    Strategy strategy = (rand() % 2) ? strategyA : strategyB;
    setStrategy(&context, strategy);
    executeStrategy(&context);

    return 0;
}