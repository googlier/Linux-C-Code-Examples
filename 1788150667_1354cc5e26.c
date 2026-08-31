#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Strategy Design Pattern
typedef struct Strategy {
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
    if (b != 0) {
        return a / b;
    }
    return 0;
}

void setStrategy(Strategy* strategy, int (*operation)(int, int)) {
    strategy->execute = operation;
}

int executeStrategy(Strategy* strategy, int a, int b) {
    return strategy->execute(a, b);
}

int main() {
    srand(time(0));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", getData(singletonInstance));

    Strategy strategy;
    int a = rand() % 100, b = rand() % 100;

    setStrategy(&strategy, add);
    printf("Addition: %d\n", executeStrategy(&strategy, a, b));

    setStrategy(&strategy, subtract);
    printf("Subtraction: %d\n", executeStrategy(&strategy, a, b));

    setStrategy(&strategy, multiply);
    printf("Multiplication: %d\n", executeStrategy(&strategy, a, b));

    setStrategy(&strategy, divide);
    printf("Division: %d\n", executeStrategy(&strategy, a, b));

    free(singletonInstance);

    return 0;
}