#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].data = newData;
        instanceCount++;
    }
    return &instances[0];
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

// Context Class
typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(Strategy*);
    void (*executeStrategy)(int);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Strategy* strategy;
    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    Context* context = (Context*)malloc(sizeof(Context));
    setStrategy(context, strategy);

    int data = rand() % 100;
    executeStrategy(context, data);

    free(strategy);
    free(context);

    return 0;
}