#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance;
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES) {
        instance.value = rand() % 100;
        instance_count++;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void StrategyA(int number) {
    printf("Strategy A: %d * 2 = %d\n", number, number * 2);
}

void StrategyB(int number) {
    printf("Strategy B: %d + 10 = %d\n", number, number + 10);
}

// Context Pattern
typedef struct {
    Strategy* strategy;
} Context;

void ContextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void ContextExecute(Context* context, int number) {
    if (context->strategy != NULL) {
        context->strategy->execute(number);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = SingletonGetInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = rand() % 2 == 0 ? (Strategy*)&StrategyA : (Strategy*)&StrategyB;
    Context context;
    ContextSetStrategy(&context, strategy);
    ContextExecute(&context, singleton->value);

    return 0;
}