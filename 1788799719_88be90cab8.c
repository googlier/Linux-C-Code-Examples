#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize with a random number
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A with data: %d\n", x);
}

void strategyB(int x) {
    printf("Executing strategy B with data: %d\n", x);
}

// Context Design Pattern
typedef struct {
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
    srand(time(NULL)); // Seed the random number generator

    // Singleton
    Singleton* singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    // Strategy
    Strategy strategies[2] = {strategyA, strategyB};
    int chosenStrategy = rand() % 2;

    // Context
    Context context;
    setStrategy(&context, &strategies[chosenStrategy]);
    executeStrategy(&context, singletonInstance->data);

    return 0;
}