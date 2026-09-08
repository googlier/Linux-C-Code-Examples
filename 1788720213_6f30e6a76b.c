#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100

typedef struct {
    int data;
    int ref_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.ref_count++;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B: %d\n", data);
}

// Context Class
typedef struct Context {
    Strategy* strategy;
    int data;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy) {
        context->strategy->execute(context->data);
    }
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Context context;
    context.data = rand() % 100;

    Strategy* strategy;
    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    setStrategy(&context, strategy);
    executeStrategy(&context);

    if (choice == 1) {
        free(strategy);
    }

    return 0;
}