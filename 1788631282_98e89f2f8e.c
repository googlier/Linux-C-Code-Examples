#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*add)(int, int);
    int (*subtract)(int, int);
} Calculator;

Calculator* calculatorInstance = NULL;

Calculator* getCalculatorInstance() {
    if (calculatorInstance == NULL) {
        calculatorInstance = (Calculator*)malloc(sizeof(Calculator));
        calculatorInstance->value = 0;
        calculatorInstance->add = (int (*)(int, int))((int (*)(int, int))calculatorInstance->add);
        calculatorInstance->subtract = (int (*)(int, int))((int (*)(int, int))calculatorInstance->subtract);
    }
    return calculatorInstance;
}

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void initializeCalculator() {
    calculatorInstance = getCalculatorInstance();
    calculatorInstance->add = add;
    calculatorInstance->subtract = subtract;
}

// Problem: Implement a function to calculate the factorial of a number using the Singleton pattern and a stack.

#define MAX_STACK_SIZE 100

typedef struct {
    int stack[MAX_STACK_SIZE];
    int top;
} Stack;

Stack* stackInstance = NULL;

Stack* getStackInstance() {
    if (stackInstance == NULL) {
        stackInstance = (Stack*)malloc(sizeof(Stack));
        stackInstance->top = -1;
    }
    return stackInstance;
}

void push(int item) {
    if (stackInstance->top < MAX_STACK_SIZE - 1) {
        stackInstance->stack[++stackInstance->top] = item;
    } else {
        printf("Stack Overflow\n");
    }
}

int pop() {
    if (stackInstance->top >= 0) {
        return stackInstance->stack[stackInstance->top--];
    } else {
        printf("Stack Underflow\n");
        return -1;
    }
}

void initializeStack() {
    stackInstance = getStackInstance();
}

int factorial(int n) {
    initializeStack();
    push(n);
    int result = 1;
    while (stackInstance->top >= 0) {
        int current = pop();
        if (current == 1) break;
        result *= current;
        push(current - 1);
    }
    return result;
}

int main() {
    srand(time(0));
    int number = rand() % 10 + 1;
    initializeCalculator();
    printf("Factorial of %d using Singleton and Stack: %d\n", number, factorial(number));
    return 0;
}