#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton design pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory design pattern
typedef int (*Operation)(int, int);

Operation createOperation(char operation) {
    switch (operation) {
        case '+': return (Operation)add;
        case '-': return (Operation)subtract;
        case '*': return (Operation)multiply;
        case '/': return (Operation)divide;
        default: return NULL;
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
    return a / b;
}

int main() {
    srand(time(NULL));

    int* data = getInstance();
    int num1 = data[rand() % ARRAY_SIZE];
    int num2 = data[rand() % ARRAY_SIZE];
    char op = (char)(rand() % 4 + '+');

    Operation operation = createOperation(op);
    if (operation != NULL) {
        int result = operation(num1, num2);
        printf("Result: %d %c %d = %d\n", num1, op, num2, result);
    } else {
        printf("Invalid operation\n");
    }

    freeInstance();
    return 0;
}