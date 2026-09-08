#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton* instances[MAX_OBJECTS] = {NULL};
    static int count = 0;

    if (instances[val % MAX_OBJECTS] == NULL) {
        instances[val % MAX_OBJECTS] = (Singleton*)malloc(sizeof(Singleton));
        instances[val % MAX_OBJECTS]->value = val;
        count++;
    }

    return instances[val % MAX_OBJECTS];
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int num) {
    printf("Strategy A: %d x 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d x 3 = %d\n", num, num * 3);
}

// Context
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int num) {
    context->strategy(num);
}

int main() {
    srand(time(NULL));

    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Singleton value: %d\n", singleton->value);

    Context context;
    Strategy strategies[] = {strategyA, strategyB};

    int randomStrategyIndex = rand() % 2;
    setStrategy(&context, strategies[randomStrategyIndex]);
    executeStrategy(&context, randomValue);

    return 0;
}