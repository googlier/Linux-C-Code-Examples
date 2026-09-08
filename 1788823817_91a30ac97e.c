#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instanceCount++;
    }
    return instance;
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
    if (b != 0) {
        return a / b;
    }
    return 0;
}

void setStrategy(Strategy* strategy, int (*operation)(int, int)) {
    strategy->execute = operation;
}

// Problem: Implement a simple calculator using the Singleton and Strategy patterns.
// The calculator should support addition, subtraction, multiplication, and division.
int main() {
    srand(time(0));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 4;

    Singleton* calc = getInstance(0);
    Strategy strategy;

    if (choice == 0) {
        setStrategy(&strategy, add);
        printf("Add: %d + %d = %d\n", a, b, strategy.execute(a, b));
    } else if (choice == 1) {
        setStrategy(&strategy, subtract);
        printf("Subtract: %d - %d = %d\n", a, b, strategy.execute(a, b));
    } else if (choice == 2) {
        setStrategy(&strategy, multiply);
        printf("Multiply: %d * %d = %d\n", a, b, strategy.execute(a, b));
    } else if (choice == 3) {
        setStrategy(&strategy, divide);
        printf("Divide: %d / %d = %d\n", a, b, strategy.execute(a, b));
    }

    free(calc);
    return 0;
}