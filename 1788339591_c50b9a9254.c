#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Define the context struct
typedef struct {
    int (*operation)(int, int);
} Context;

// Define the strategy interface
typedef int (*Strategy)(int, int);

// Define the concrete strategy for addition
int Add(int a, int b) {
    return a + b;
}

// Define the concrete strategy for subtraction
int Subtract(int a, int b) {
    return a - b;
}

// Define the concrete strategy for multiplication
int Multiply(int a, int b) {
    return a * b;
}

// Define the concrete strategy for division
int Divide(int a, int b) {
    if (b != 0) {
        return a / b;
    } else {
        return 0;
    }
}

// Set the strategy in the context
void SetStrategy(Context *context, Strategy strategy) {
    context->operation = strategy;
}

// Execute the strategy
int ExecuteStrategy(Context *context, int a, int b) {
    return context->operation(a, b);
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 4;

    Context context;
    if (choice == 0) {
        SetStrategy(&context, Add);
    } else if (choice == 1) {
        SetStrategy(&context, Subtract);
    } else if (choice == 2) {
        SetStrategy(&context, Multiply);
    } else {
        SetStrategy(&context, Divide);
    }

    int result = ExecuteStrategy(&context, a, b);
    printf("Result of %d %s %d = %d\n", a, choice == 0 ? "+" : choice == 1 ? "-" : choice == 2 ? "*" : "/", b, result);

    return 0;
}