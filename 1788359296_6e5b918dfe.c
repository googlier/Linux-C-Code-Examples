#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*) malloc(sizeof(Singleton));
            instance->value = rand() % 100;
        }
        instanceCount++;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: Value = %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: Value = %d\n", value + 5);
}

// Context
typedef struct {
    Strategy *strategy;
    void (*setStrategy)(Strategy*);
    void (*executeStrategy)(int);
} Context;

void contextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void contextExecuteStrategy(Context *context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy strategies[2] = {strategy1, strategy2};

    contextSetStrategy(&context, &strategies[rand() % 2]);

    Singleton *singleton = getInstance();
    contextExecuteStrategy(&context, singleton->value);

    free(singleton);

    return 0;
}