#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getSingletonInstance(int value) {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*operation)();
} Strategy;

void strategy1() {
    printf("Executing strategy 1\n");
}

void strategy2() {
    printf("Executing strategy 2\n");
}

// Context using Strategy Design Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    if (context->strategy != NULL) {
        context->strategy->operation();
    }
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton *singleton = getSingletonInstance(rand() % 100);
    printf("Singleton value: %d\n", singleton->value);

    // Create Strategy
    Strategy *strategy = (rand() % 2 == 0) ? &strategy1 : &strategy2;

    // Create Context and set Strategy
    Context context;
    setStrategy(&context, strategy);

    // Execute Strategy
    executeStrategy(&context);

    return 0;
}