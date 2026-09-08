#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;

    Context context;
    setStrategy(&context, strategy);
    executeStrategy(&context);

    return 0;
}