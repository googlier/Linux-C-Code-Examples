#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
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
    } else {
        return 0; // Handle division by zero
    }
}

void set_strategy(Strategy* s, int (*func)(int, int)) {
    s->execute = func;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 4;

    Strategy strategy;
    if (choice == 0) {
        set_strategy(&strategy, add);
    } else if (choice == 1) {
        set_strategy(&strategy, subtract);
    } else if (choice == 2) {
        set_strategy(&strategy, multiply);
    } else {
        set_strategy(&strategy, divide);
    }

    int result = strategy.execute(a, b);
    printf("Result: %d\n", result);

    return 0;
}