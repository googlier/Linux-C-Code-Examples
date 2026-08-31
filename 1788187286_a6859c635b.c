#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*add)(int, int);
    int (*subtract)(int, int);
} Calculator;

Calculator* calculator;

Calculator* get_calculator() {
    if (calculator == NULL) {
        calculator = (Calculator*)malloc(sizeof(Calculator));
        calculator->value = 0;
        calculator->add = (int (*)(int, int))(&calculator->value +=);
        calculator->subtract = (int (*)(int, int))(&calculator->value -=);
    }
    return calculator;
}

// Problem: Implement a function to calculate the factorial of a number using a loop

int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    srand(time(0));
    int number = rand() % 10 + 1;
    printf("Number: %d\n", number);
    printf("Factorial: %d\n", factorial(number));
    return 0;
}