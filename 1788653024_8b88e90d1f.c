#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;
    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        count++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value * 2);
}

// Context
typedef struct Context {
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

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy1Instance = (Strategy*)malloc(sizeof(Strategy));
    strategy1Instance->execute = strategy1;

    Strategy* strategy2Instance = (Strategy*)malloc(sizeof(Strategy));
    strategy2Instance->execute = strategy2;

    Context* context = (Context*)malloc(sizeof(Context));

    setStrategy(context, strategy1Instance);
    executeStrategy(context, singleton->value);

    setStrategy(context, strategy2Instance);
    executeStrategy(context, singleton->value);

    free(strategy1Instance);
    free(strategy2Instance);
    free(context);

    free(singleton);

    return 0;
}