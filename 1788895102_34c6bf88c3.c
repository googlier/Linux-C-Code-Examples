#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: %d\n", data);
}

void strategy2(int data) {
    printf("Strategy 2: %d\n", data * 2);
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategy1 = {strategy1};
    Strategy strategy2 = {strategy2};

    Context context;
    setStrategy(&context, &strategy1);
    executeStrategy(&context, singleton->data);

    setStrategy(&context, &strategy2);
    executeStrategy(&context, singleton->data);

    return 0;
}