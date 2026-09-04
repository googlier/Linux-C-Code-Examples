#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

// Strategy Pattern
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

void setStrategy(Strategy *strategy, int (*func)(int, int)) {
    strategy->execute = func;
}

int main() {
    srand(time(NULL));

    Strategy strategy;
    int operation = rand() % 4;

    switch (operation) {
        case 0:
            setStrategy(&strategy, add);
            break;
        case 1:
            setStrategy(&strategy, subtract);
            break;
        case 2:
            setStrategy(&strategy, multiply);
            break;
        case 3:
            setStrategy(&strategy, divide);
            break;
    }

    int num1 = rand() % 100;
    int num2 = rand() % 100;

    printf("Operation: %d\n", getInstance());
    printf("Result: %d\n", strategy.execute(num1, num2));

    return 0;
}