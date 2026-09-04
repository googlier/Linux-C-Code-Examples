#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int v) {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        instance.value = v;
        instanceCount++;
        return &instance;
    } else {
        printf("Instance limit reached\n");
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int v) {
    printf("Executing strategy A: %d\n", v * 2);
}

void strategyB(int v) {
    printf("Executing strategy B: %d\n", v * 3);
}

// Context
typedef struct {
    Strategy* strategy;
    int data;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(NULL));

    int choice = rand() % 2;
    int data = rand() % 100;

    Strategy* strategy;
    if (choice == 0) {
        strategy = (Strategy*)&strategyA;
    } else {
        strategy = (Strategy*)&strategyB;
    }

    Context context;
    setStrategy(&context, strategy);
    context.data = data;

    executeStrategy(&context);

    int v = rand() % 100;
    Singleton* singleton = getInstance(v);
    if (singleton != NULL) {
        printf("Singleton value: %d\n", singleton->value);
    }

    return 0;
}