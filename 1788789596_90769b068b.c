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
    if (b == 0) return 0;
    return a / b;
}

typedef int (*Operation)(int, int);

Operation get_operation(char op) {
    switch (op) {
        case '+': return add;
        case '-': return subtract;
        case '*': return multiply;
        case '/': return divide;
        default: return NULL;
    }
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    char op = 'A' + (rand() % 4);
    Operation func = get_operation(op);

    if (func != NULL) {
        int result = func(a, b);
        printf("%d %c %d = %d\n", a, op, b, result);
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}