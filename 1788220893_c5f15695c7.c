#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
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
    else return 0;
}

Strategy strategies[] = { {add}, {subtract}, {multiply}, {divide} };

int main() {
    srand(time(NULL));
    int num1 = rand() % 100, num2 = rand() % 100, choice = rand() % 4;
    
    printf("Random Numbers: %d and %d\n", num1, num2);
    printf("Selected Operation: ");
    switch(choice) {
        case 0: printf("Addition\n"); break;
        case 1: printf("Subtraction\n"); break;
        case 2: printf("Multiplication\n"); break;
        case 3: printf("Division\n"); break;
    }
    
    int result = strategies[choice].execute(num1, num2);
    printf("Result: %d\n", result);
    
    return 0;
}