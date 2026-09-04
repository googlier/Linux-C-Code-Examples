#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
// Problem: Implement a program that calculates the sum of two numbers using two different strategies: addition and multiplication.

// Strategy interface
typedef int (*Strategy)(int, int);

// Addition strategy
int addition(int a, int b) {
    return a + b;
}

// Multiplication strategy
int multiplication(int a, int b) {
    return a * b;
}

// Context
typedef struct {
    Strategy strategy;
} Context;

// Set strategy
void set_strategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

// Execute strategy
int execute_strategy(Context *context, int a, int b) {
    return context->strategy(a, b);
}

int main() {
    Context context;
    srand(time(NULL));
    int strategy = rand() % 2; // Randomly choose strategy

    if (strategy == 0) {
        set_strategy(&context, addition);
    } else {
        set_strategy(&context, multiplication);
    }

    int a = rand() % 10;
    int b = rand() % 10;

    int result = execute_strategy(&context, a, b);
    printf("Result of %d and %d using random strategy: %d\n", a, b, result);

    return 0;
}