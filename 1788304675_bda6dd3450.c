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
    if (b != 0) {
        return a / b;
    } else {
        return -1;
    }
}

typedef struct {
    int (*operation)(int, int);
} Calculator;

int main() {
    srand(time(NULL));
    Calculator calc;
    int a = rand() % 100;
    int b = rand() % 100;

    int choice = rand() % 4;
    switch (choice) {
        case 0:
            calc.operation = add;
            break;
        case 1:
            calc.operation = subtract;
            break;
        case 2:
            calc.operation = multiply;
            break;
        case 3:
            calc.operation = divide;
            break;
    }

    int result = calc.operation(a, b);
    printf("Result of operation: %d\n", result);

    return 0;
}