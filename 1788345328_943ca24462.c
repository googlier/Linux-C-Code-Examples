#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

// Context Class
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
    srand(time(NULL));

    Singleton *singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};

    Context context;
    setStrategy(&context, &strategyAInstance);

    executeStrategy(&context, singletonInstance->data);

    setStrategy(&context, &strategyBInstance);

    executeStrategy(&context, singletonInstance->data);

    return 0;
}