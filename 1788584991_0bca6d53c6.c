#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Strategy
typedef struct {
    int (*operation)(int, int);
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
    if (b == 0) return -1;
    return a / b;
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int numbers[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        numbers[i] = rand() % 100;
    }

    Strategy strategy;
    int operation = rand() % 4;
    switch (operation) {
        case 0:
            strategy.operation = add;
            break;
        case 1:
            strategy.operation = subtract;
            break;
        case 2:
            strategy.operation = multiply;
            break;
        case 3:
            strategy.operation = divide;
            break;
    }

    int result = strategy.operation(numbers[0], numbers[1]);
    printf("Array: ");
    print_array(numbers, ARRAY_SIZE);
    printf("Operation: %d\n", operation);
    printf("Result: %d\n", result);

    return 0;
}