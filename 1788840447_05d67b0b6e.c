#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
    int (*add)(int);
    int (*subtract)(int);
} Calculator;

Calculator* calculatorInstance = NULL;

Calculator* getCalculatorInstance() {
    if (calculatorInstance == NULL) {
        calculatorInstance = (Calculator*)malloc(sizeof(Calculator));
        calculatorInstance->value = 0;
        calculatorInstance->add = (int (*)(int)) (calculatorInstance->value += 1);
        calculatorInstance->subtract = (int (*)(int)) (calculatorInstance->value -= 1);
    }
    return calculatorInstance;
}

// Problem: Generate a random number between 1 and 100, then add it to the Singleton Calculator's value
int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;

    Calculator* calc = getCalculatorInstance();
    calc->add(randomNumber);

    printf("The calculated value is: %d\n", calc->value);

    free(calc);
    return 0;
}