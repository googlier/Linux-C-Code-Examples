#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->value = value;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
    int value;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->value);
    }
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton *singleton = getInstance(42);
    printf("Singleton value: %d\n", singleton->value);

    // Create Strategies
    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};

    // Create Context and set Strategy
    Context context;
    setStrategy(&context, &strategyAInstance);

    // Execute Strategy
    executeStrategy(&context);
    context.value = rand() % 100;
    executeStrategy(&context);

    // Change Strategy
    setStrategy(&context, &strategyBInstance);
    executeStrategy(&context);

    return 0;
}