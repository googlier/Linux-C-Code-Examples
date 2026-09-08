#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100; // Initialize with a random value between 0 and 99
    }
    return instance;
}

// Factory Pattern
typedef int (*Operation)(int, int);

Operation getOperation(char op) {
    switch (op) {
        case '+': return (Operation)add;
        case '-': return (Operation)subtract;
        case '*': return (Operation)multiply;
        case '/': return (Operation)divide;
        default: return NULL;
    }
}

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
    return -1; // Handle division by zero
}

int main() {
    srand(time(0)); // Seed the random number generator

    // Singleton Pattern Usage
    printf("Random number from Singleton: %d\n", *getInstance());

    // Factory Pattern Usage
    char op = rand() % 4 + '+'; // Randomly choose an operation
    Operation opFunc = getOperation(op);
    int a = rand() % 100;
    int b = rand() % 100;
    if (opFunc) {
        printf("Operation: %c, Result: %d\n", op, opFunc(a, b));
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}