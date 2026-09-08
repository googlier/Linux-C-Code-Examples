#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance = {0, 0};
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        instance.value = rand() % 100;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void StrategyB(int value) {
    printf("Strategy B: %d\n", value * 2);
}

void StrategyC(int value) {
    printf("Strategy C: %d\n", value * value);
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void ContextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void ContextExecute(Context* context, int value) {
    if (context->strategy) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy* strategies[] = {StrategyA, StrategyB, StrategyC};
    int num_strategies = sizeof(strategies) / sizeof(strategies[0]);

    for (int i = 0; i < 10; i++) {
        Singleton* singleton = SingletonGetInstance();
        ContextSetStrategy(&context, strategies[rand() % num_strategies]);
        ContextExecute(&context, singleton->value);
    }

    return 0;
}