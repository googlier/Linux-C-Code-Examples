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
        return 0;
    }
    return a / b;
}

typedef struct {
    int (*operation)(int, int);
} Operation;

Operation get_operation(char operator) {
    Operation ops[4] = {
        {add},
        {subtract},
        {multiply},
        {divide}
    };
    srand(time(NULL));
    int index = rand() % 4;
    return ops[index];
}

int main() {
    char operator;
    int a, b;

    printf("Enter an operator (+, -, *, /): ");
    scanf("%c", &operator);

    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);

    Operation op = get_operation(operator);

    if (op.operation == divide && b == 0) {
        printf("Error: Division by zero\n");
        return 1;
    }

    int result = op.operation(a, b);
    printf("Result: %d\n", result);

    return 0;
}