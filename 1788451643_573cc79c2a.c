#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + data);
}

// Context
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

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);
    freeInstance(singletonInstance);

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (rand() % 2 == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    Context* context = (Context*)malloc(sizeof(Context));
    setStrategy(context, strategy);

    executeStrategy(context, singletonInstance->data);

    free(strategy);
    free(context);

    return 0;
}