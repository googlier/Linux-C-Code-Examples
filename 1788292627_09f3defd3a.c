#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern in C
typedef struct {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100; // Initialize with a random value
        firstTime = 0;
    }
    return &instance;
}

// Strategy design pattern in C
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

Strategy strategies[] = {strategyA, strategyB};

// Context class in C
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
    srand(time(NULL)); // Seed for random number generation

    Singleton* instance = getSingletonInstance();
    printf("Singleton value: %d\n", instance->value);

    Context context;
    setStrategy(&context, strategies[rand() % 2]); // Randomly select a strategy

    executeStrategy(&context, instance->value);

    return 0;
}