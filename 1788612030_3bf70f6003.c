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
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: Value doubled -> %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: Value halved -> %d\n", value / 2);
}

// Context using Strategy
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance(rand() % 100);
    printf("Singleton value: %d\n", singleton->value);

    Strategy strategies[2] = { {strategy1}, {strategy2} };
    Context context;

    setStrategy(&context, &strategies[rand() % 2]);
    executeStrategy(&context, singleton->value);

    free(singleton);
    return 0;
}