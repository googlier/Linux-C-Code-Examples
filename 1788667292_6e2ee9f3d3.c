#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCE 1
int instance_count = 0;

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Random data initialization
        return instance;
    }
    return NULL;
}

void freeInstance(Singleton* instance) {
    if (instance) {
        free(instance);
        instance_count--;
    }
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data doubled = %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data halved = %d\n", data / 2);
}

Strategy strategies[] = { {strategyA}, {strategyB} };
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Context Pattern Implementation
typedef struct {
    Strategy* strategy;
    void (*setStrategy)(Strategy*);
    void (*executeStrategy)(int);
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
    srand(time(NULL));

    Singleton* singleton = getInstance();
    if (singleton) {
        printf("Singleton Data: %d\n", singleton->data);
        freeInstance(singleton);
    }

    Context context;
    context.setStrategy = setStrategy;
    context.executeStrategy = executeStrategy;

    int data = rand() % 100;
    int strategy_index = rand() % strategy_count;
    context.setStrategy(&context, &strategies[strategy_index]);
    context.executeStrategy(&context, data);

    return 0;
}