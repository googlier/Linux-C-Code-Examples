#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d + 10 = %d\n", value, value + 10);
}

Strategy strategies[2] = {{strategyA}, {strategyB}};

// Context Design Pattern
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

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    Context context;
    setStrategy(&context, &strategies[rand() % 2]);
    executeStrategy(&context, instance->value);

    return 0;
}