#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
    int (*operation)(int, int);
} Operation;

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

int apply_operation(Operation op, int a, int b) {
    return op.operation(a, b);
}

int main() {
    srand(time(NULL));
    Operation ops[4] = {
        {.data = 1, .operation = add},
        {.data = 2, .operation = subtract},
        {.data = 3, .operation = multiply},
        {.data = 4, .operation = divide}
    };

    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int result = arr[0];
    for (int i = 1; i < SIZE; i++) {
        int random_op = rand() % 4;
        result = apply_operation(ops[random_op], result, arr[i]);
    }

    printf("Result: %d\n", result);
    return 0;
}