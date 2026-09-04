#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory pattern
typedef struct Factory {
    void* (*createInstance)(int);
} Factory;

Factory factory = {
    .createInstance = getInstance
};

// Strategy pattern
typedef void (*Strategy)(int);

void strategy1(int value) {
    printf("Strategy 1: Value multiplied by 2 = %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: Value divided by 2 = %d\n", value / 2);
}

Strategy strategies[] = {strategy1, strategy2};
int strategyIndex = 0;

// Context pattern
typedef struct Context {
    int value;
    Strategy strategy;
} Context;

void executeStrategy(Context* context) {
    context->strategy(context->value);
}

int main() {
    srand(time(NULL));
    int value = rand() % MAX;
    Singleton* singleton = factory.createInstance(value);
    Context context = {singleton->value, strategies[strategyIndex % 2]};

    executeStrategy(&context);

    strategyIndex++;
    return 0;
}