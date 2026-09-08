#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % SIZE;
        instance->instance = instance;
    }
    return instance;
}

void destroyInstance(Singleton* instance) {
    if (instance != NULL) {
        free(instance);
    }
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B: %d\n", data);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Strategy strategies[] = {strategyA, strategyB};
    Context context;
    setStrategy(&context, strategies[rand() % 2]);

    executeStrategy(&context, singleton->data);

    destroyInstance(singleton);

    return 0;
}