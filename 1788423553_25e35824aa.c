#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Executing strategy 1 with data: %d\n", data);
}

void strategy2(int data) {
    printf("Executing strategy 2 with data: %d\n", data);
}

// Context design pattern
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
    srand(time(0));

    // Create singleton instance
    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    // Create context and set strategy
    Context context;
    Strategy* strategy = (rand() % 2 == 0) ? strategy1 : strategy2;
    setStrategy(&context, strategy);

    // Execute strategy
    executeStrategy(&context, singleton->data);

    return 0;
}