#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

// Context Class
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyA;

    setStrategy(&context, strategy);
    executeStrategy(&context, rand() % 100);

    Singleton *singleton = getInstance();
    singleton->data = rand() % 100;

    strategy->execute = strategyB;
    executeStrategy(&context, singleton->data);

    free(strategy);

    return 0;
}