#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Factory Method Design Pattern
typedef int (*Operation)(int, int);

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Operation getOperation(char op) {
    switch (op) {
        case '+': return add;
        case '-': return subtract;
        default: return NULL;
    }
}

int main() {
    srand(time(0));

    int num1 = rand() % 100;
    int num2 = rand() % 100;
    char op = rand() % 2 == 0 ? '+' : '-';

    int* singleton = getInstance();
    printf("Singleton Value: %d\n", *singleton);

    Operation operation = getOperation(op);
    if (operation != NULL) {
        int result = operation(num1, num2);
        printf("Result of %d %c %d = %d\n", num1, op, num2, result);
    } else {
        printf("Invalid operation\n");
    }

    free(singleton);
    return 0;
}