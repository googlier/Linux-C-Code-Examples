#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
int instance_count = 0;

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        return instance;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * 2);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton Value: %d\n", singleton->value);
        free(singleton);
    } else {
        printf("Singleton instance limit reached\n");
    }

    // Strategy
    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};

    Context contextA;
    Context contextB;

    setStrategy(&contextA, &strategyAInstance);
    setStrategy(&contextB, &strategyBInstance);

    executeStrategy(&contextA, 5);
    executeStrategy(&contextB, 10);

    return 0;
}