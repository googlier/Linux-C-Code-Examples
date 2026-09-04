#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
// Problem: Implement a simple calculator that supports addition, subtraction, multiplication, and division.

// Strategy Interface
typedef struct {
    int (*execute)(int, int);
} Strategy;

// Concrete Strategy: Addition
int add(int a, int b) {
    return a + b;
}

// Concrete Strategy: Subtraction
int subtract(int a, int b) {
    return a - b;
}

// Concrete Strategy: Multiplication
int multiply(int a, int b) {
    return a * b;
}

// Concrete Strategy: Division
int divide(int a, int b) {
    if (b != 0) return a / b;
    else return 0; // Handle division by zero
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

// Set Strategy
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute Strategy
int execute(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(0));
    Context context;
    Strategy* strategies[] = {&add, &subtract, &multiply, &divide};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % numStrategies;

    setStrategy(&context, strategies[choice]);
    int result = execute(&context, a, b);

    printf("Result of %d %c %d = %d\n", a, choice == 0 ? '+' : (choice == 1 ? '-' : (choice == 2 ? '*' : '/')), b, result);

    return 0;
}