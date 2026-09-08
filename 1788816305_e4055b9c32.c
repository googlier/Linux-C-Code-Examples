#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    if (b == 0) {
        printf("Error: Division by zero\n");
        exit(1);
    }
    return a / b;
}

typedef int (*Operation)(int, int);

Operation get_operation(char op) {
    switch (op) {
        case '+':
            return add;
        case '-':
            return subtract;
        case '*':
            return multiply;
        case '/':
            return divide;
        default:
            printf("Error: Invalid operation\n");
            exit(1);
        }
}

int main() {
    srand(time(NULL));

    int a = rand() % 100;
    int b = rand() % 100;
    char op = "+-*/"[rand() % 4];

    Operation operation = get_operation(op);

    printf("Result of %d %c %d = %d\n", a, op, b, operation(a, b));

    return 0;
}