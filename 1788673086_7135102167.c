#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*add)(int, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.add = (int (*)(int, int))(&instance.data + 1);
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b == 0) {
        printf("Error: Division by zero\n");
        return -1;
    }
    return a / b;
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(0));
    int a = rand() % 100;
    int b = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->data = a;

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int (*operation)(int, int) = (rand() % 4 == 0) ? add : (rand() % 4 == 1) ? subtract : (rand() % 4 == 2) ? multiply : divide;
    strategy->execute = operation;

    Context context;
    setStrategy(&context, strategy);

    int result = executeStrategy(&context, a, b);
    printf("Result: %d\n", result);

    free(strategy);

    return 0;
}