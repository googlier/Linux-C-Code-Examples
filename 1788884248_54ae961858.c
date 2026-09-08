#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static int* instance = NULL;

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
        instance_count++;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int* value) {
    *value += 10;
}

void strategyB(int* value) {
    *value -= 5;
}

// Context Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int* value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));
    Context context;
    setStrategy(&context, &strategyA);
    int* value = getInstance();
    executeStrategy(&context, value);
    printf("Value: %d\n", *value);
    return 0;
}