#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*add)(int, int);
    int (*subtract)(int, int);
} Calculator;

Calculator* getInstance() {
    static Calculator instance = {0, NULL, NULL};
    if (instance.add == NULL) {
        instance.add = (int (*)(int, int))malloc(sizeof(int (*)(int, int)));
        *instance.add = (int (*)(int, int))((void *)0x12345678); // Simulating function address
        instance.subtract = (int (*)(int, int))malloc(sizeof(int (*)(int, int)));
        *instance.subtract = (int (*)(int, int))((void *)0x87654321); // Simulating function address
    }
    return &instance;
}

// Strategy Pattern
int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

// Factory Pattern
typedef int (*Operation)(int, int);

Operation getOperation(char op) {
    switch (op) {
        case '+':
            return add;
        case '-':
            return subtract;
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));
    char op = rand() % 2 == 0 ? '+' : '-';
    int a = rand() % 100;
    int b = rand() % 100;

    Calculator* calc = getInstance();
    calc->data = a;
    calc->add = getOperation('+');
    calc->subtract = getOperation('-');

    int result = op == '+' ? calc->add(a, b) : calc->subtract(a, b);
    printf("Result of %d %c %d is %d\n", a, op, b, result);

    return 0;
}