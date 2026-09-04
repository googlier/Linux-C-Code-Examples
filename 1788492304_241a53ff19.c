#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

// Context using Strategy
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int a, int b) {
    return context->strategy->operation(a, b);
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = rand() % 100;

    // Create Strategies
    Strategy addStrategy = {add};
    Strategy subtractStrategy = {subtract};

    // Create Context and set initial strategy
    Context context;
    setStrategy(&context, &addStrategy);

    // Perform operation using current strategy
    int result = executeStrategy(&context, singletonInstance->value, 50);
    printf("Result: %d\n", result);

    // Change strategy at runtime
    setStrategy(&context, &subtractStrategy);

    // Perform operation with new strategy
    result = executeStrategy(&context, singletonInstance->value, 30);
    printf("Result: %d\n", result);

    return 0;
}