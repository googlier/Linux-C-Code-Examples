#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int* value) {
    *value += 10;
}

void strategyB(int* value) {
    *value -= 5;
}

// Context Design Pattern
typedef struct {
    Strategy strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy.execute(&context->value);
}

int main() {
    srand(time(NULL));

    Context context;
    context.value = rand() % 100;
    printf("Initial Value: %d\n", context.value);

    Strategy strategy = (rand() % 2 == 0) ? strategyA : strategyB;
    setStrategy(&context, strategy);
    executeStrategy(&context);

    printf("Final Value: %d\n", context.value);

    return 0;
}