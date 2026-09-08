#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int* singletonInstance = NULL;

int* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(sizeof(int));
        *singletonInstance = rand() % 100;
    }
    return singletonInstance;
}

// Factory Design Pattern
typedef int (*Operation)(int, int);

Operation getOperation(char op) {
    switch (op) {
        case '+':
            return (Operation)(int(*)(int, int))add;
        case '-':
            return (Operation)(int(*)(int, int))subtract;
        case '*':
            return (Operation)(int(*)(int, int))multiply;
        case '/':
            return (Operation)(int(*)(int, int))divide;
        default:
            return NULL;
    }
}

int add(int a, int b) { return a + b; }
int subtract(int a, int b) { return a - b; }
int multiply(int a, int b) { return a * b; }
int divide(int a, int b) { return b != 0 ? a / b : 0; }

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    printf("Singleton Instance Value: %d\n", *getInstance());

    // Factory Pattern Usage
    int a = rand() % 10;
    int b = rand() % 10;
    char op = rand() % 4 + '+';
    Operation operation = getOperation(op);
    if (operation != NULL) {
        printf("%d %c %d = %d\n", a, op, b, operation(a, b));
    } else {
        printf("Invalid operation\n");
    }

    // Free Singleton Instance
    free(singletonInstance);
    singletonInstance = NULL;

    return 0;
}