#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    Operation operations[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
        int op = rand() % 3;
        if (op == 0) {
            operations[i].operation = add;
        } else if (op == 1) {
            operations[i].operation = subtract;
        } else {
            operations[i].operation = multiply;
        }
        operations[i].data = rand() % 100;
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d %c %d = %d\n", array[i], (operations[i].operation == add) ? '+' : ((operations[i].operation == subtract) ? '-' : '*'), operations[i].data, operations[i].operation(array[i], operations[i].data));
    }

    return 0;
}