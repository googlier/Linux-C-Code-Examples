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
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

void strategyC(int data) {
    printf("Strategy C: %d\n", data / 2);
}

// Context Design Pattern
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
    printf("Singleton Data: %d\n", singleton->data);
    
    Strategy* strategies[] = {strategyA, strategyB, strategyC};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);
    
    Context context;
    
    for (int i = 0; i < 5; i++) {
        int index = rand() % numStrategies;
        setStrategy(&context, (Strategy*)strategies[index]);
        executeStrategy(&context, singleton->data);
    }
    
    return 0;
}