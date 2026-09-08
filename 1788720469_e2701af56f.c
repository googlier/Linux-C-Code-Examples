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

int main() {
    srand(time(NULL));
    int a = rand() % 100 + 1;
    int b = rand() % 100 + 1;
    char op = rand() % 4 + 'a';

    switch (op) {
        case 'a':
            printf("%d + %d = %d\n", a, b, add(a, b));
            break;
        case 'b':
            printf("%d - %d = %d\n", a, b, subtract(a, b));
            break;
        case 'c':
            printf("%d * %d = %d\n", a, b, multiply(a, b));
            break;
        case 'd':
            printf("%d / %d = %d\n", a, b, divide(a, b));
            break;
        default:
            printf("Invalid operator\n");
            break;
    }

    return 0;
}