#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Factory design pattern
typedef int (*OperationFunc)(int, int);

OperationFunc getOperation(char op) {
    switch (op) {
        case '+':
            return &add;
        case '-':
            return &subtract;
        case '*':
            return &multiply;
        case '/':
            return &divide;
        default:
            return NULL;
    }
}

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
        return -1; // Error code for division by zero
    }
    return a / b;
}

int main() {
    srand(time(0));

    int a = rand() % 100;
    int b = rand() % 100;
    char op = rand() % 4 + '+';

    OperationFunc operation = getOperation(op);
    if (operation != NULL) {
        printf("%d %c %d = %d\n", a, op, b, operation(a, b));
    } else {
        printf("Invalid operation\n");
    }

    int *singletonInstance = getInstance();
    printf("Singleton value: %d\n", (*singletonInstance)++);
    (*singletonInstance)++;

    free(instance);

    return 0;
}