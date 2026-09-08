#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance_count++;
    }
    return instance;
}

void destroySingletonInstance() {
    if (instance) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy strategyAInstance = {strategyA};
Strategy strategyBInstance = {strategyB};

// Context Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy) {
        context->strategy->execute(data);
    }
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Context context;
    if (choice == 0) {
        setStrategy(&context, &strategyAInstance);
    } else {
        setStrategy(&context, &strategyBInstance);
    }

    int data = rand() % 100;
    executeStrategy(&context, data);

    destroySingletonInstance();

    return 0;
}