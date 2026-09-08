#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy pattern implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

// Context pattern implementation
typedef struct {
    Strategy* strategy;
    void (*setStrategy)(Strategy*);
    void (*executeStrategy)(int);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));

    // Create a context object
    Context context;
    setStrategy(&context, NULL);

    // Create singleton instance
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Choose a random strategy
    int strategyChoice = rand() % 2;
    Strategy* strategy = strategyChoice == 0 ? (Strategy*)&strategyA : (Strategy*)&strategyB;

    // Set the strategy in the context
    setStrategy(&context, strategy);

    // Execute the strategy
    executeStrategy(&context, singleton->data);

    return 0;
}