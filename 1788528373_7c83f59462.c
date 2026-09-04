#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int value) {
    return value * 2;
}

int strategyB(int value) {
    return value + 10;
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int value) {
    return context->strategy->execute(value);
}

int main() {
    srand(time(0));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Strategy* strategy = (rand() % 2) ? strategyA : strategyB;
    Context context;
    setStrategy(&context, strategy);

    int result = executeStrategy(&context, singletonInstance->data);
    printf("Strategy Result: %d\n", result);

    return 0;
}