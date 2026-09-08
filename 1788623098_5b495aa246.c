#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

// Strategy Design Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* createAddStrategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->operation = add;
    return strategy;
}

Strategy* createSubtractStrategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->operation = subtract;
    return strategy;
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
    int (*execute)(int, int);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int a, int b) {
    return context->strategy->operation(a, b);
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Factory* factory = createFactory();
    Context* context = (Context*)malloc(sizeof(Context));

    Strategy* strategy = (choice == 0) ? createAddStrategy() : createSubtractStrategy();

    setStrategy(context, strategy);

    int a = rand() % 100;
    int b = rand() % 100;

    int result = executeStrategy(context, a, b);

    printf("Result: %d\n", result);

    free(factory);
    free(context);
    free(strategy);

    return 0;
}