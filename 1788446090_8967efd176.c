#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.value = rand() % 100;
        instance.instance_count++;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int x) {
    printf("Strategy 1: %d * 2 = %d\n", x, x * 2);
}

void strategy2(int x) {
    printf("Strategy 2: %d * 3 = %d\n", x, x * 3);
}

void strategy3(int x) {
    printf("Strategy 3: %d + 10 = %d\n", x, x + 10);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void context_setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void context_execute(Context* context, int x) {
    if (context->strategy != NULL) {
        context->strategy->execute(x);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Strategy strategies[] = {strategy1, strategy2, strategy3};
    int strategyIndex = rand() % 3;

    Context context;
    context_setStrategy(&context, &strategies[strategyIndex]);
    context_execute(&context, singletonInstance->value);

    return 0;
}