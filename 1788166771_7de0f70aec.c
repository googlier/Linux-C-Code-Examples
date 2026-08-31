#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

void* getInstance() {
    if (instance == 0) {
        instance = 1;
        return (void*)1;
    }
    return (void*)0;
}

// Factory Design Pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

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
    int choice = rand() % 2;

    // Singleton Pattern Usage
    void* singletonInstance = getInstance();
    if (singletonInstance) {
        printf("Singleton Instance Created\n");
    } else {
        printf("Singleton Instance Already Created\n");
    }

    // Factory Pattern Usage
    char op = choice ? '+' : '-';
    Operation operation = getOperation(op);
    if (operation) {
        int a = rand() % 100;
        int b = rand() % 100;
        printf("Operation: %c, a: %d, b: %d\n", op, a, b);
        operation(a, b);
    } else {
        printf("Invalid Operation\n");
    }

    return 0;
}