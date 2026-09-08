#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].data = value;
        count++;
        return &instances[0];
    }
    return NULL;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

// Factory Method Pattern
typedef struct {
    Strategy* (*createStrategy)();
} Factory;

Factory factoryA = {strategyA};
Factory factoryB = {strategyB};

// Context Pattern
typedef struct {
    Factory factory;
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Factory factory) {
    context->factory = factory;
    context->strategy = factory.createStrategy();
}

void executeStrategy(Context* context, int value) {
    if (context->strategy) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    Singleton* singletonInstance = getInstance(value);
    if (singletonInstance) {
        printf("Singleton instance created with value: %d\n", singletonInstance->data);
    } else {
        printf("Failed to create singleton instance\n");
    }

    Context context;
    if (rand() % 2 == 0) {
        setStrategy(&context, factoryA);
    } else {
        setStrategy(&context, factoryB);
    }

    executeStrategy(&context, value);

    return 0;
}