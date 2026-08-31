#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instanceCount;
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCES) {
        instance.instanceCount++;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

// Context Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(0));

    Context context;
    setStrategy(&context, (Strategy*)&strategyA);
    executeStrategy(&context, getInstance()->data);

    setStrategy(&context, (Strategy*)&strategyB);
    executeStrategy(&context, getInstance()->data);

    return 0;
}