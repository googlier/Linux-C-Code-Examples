#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeStrategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void executeStrategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    Strategy* strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = executeStrategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = executeStrategyB;
    }

    Context* context = (Context*)malloc(sizeof(Context));
    setStrategy(context, strategy);

    executeStrategy(context, singleton->data);

    free(strategy);
    free(context);

    return 0;
}