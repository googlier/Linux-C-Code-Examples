#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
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
    if (b != 0) return a / b;
    return 0;
}

void setStrategy(Strategy* strategy, int choice) {
    switch (choice) {
        case 1:
            strategy->execute = add;
            break;
        case 2:
            strategy->execute = subtract;
            break;
        case 3:
            strategy->execute = multiply;
            break;
        case 4:
            strategy->execute = divide;
            break;
        default:
            strategy->execute = NULL;
            break;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Strategy strategy;
    int choice = rand() % 4 + 1;
    setStrategy(&strategy, choice);

    int a = rand() % 10;
    int b = rand() % 10;

    if (strategy.execute) {
        printf("Result: %d\n", strategy.execute(a, b));
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}