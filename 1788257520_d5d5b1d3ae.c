#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value initialization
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

void setStrategy(Strategy* strategy, int (*func)(int, int)) {
    strategy->execute = func;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategy;
    int a = rand() % 100;
    int b = rand() % 100;

    setStrategy(&strategy, add);
    printf("Addition: %d + %d = %d\n", a, b, strategy.execute(a, b));

    setStrategy(&strategy, subtract);
    printf("Subtraction: %d - %d = %d\n", a, b, strategy.execute(a, b));

    setStrategy(&strategy, multiply);
    printf("Multiplication: %d * %d = %d\n", a, b, strategy.execute(a, b));

    setStrategy(&strategy, divide);
    printf("Division: %d / %d = %d\n", a, b, strategy.execute(a, b));

    return 0;
}