#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand();
    return &instance;
}

// Strategy Pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

void multiply(int a, int b) {
    printf("Result: %d\n", a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        printf("Result: %.2f\n", (float)a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

// Factory Pattern
typedef struct {
    Operation operation;
} OperationFactory;

OperationFactory* getOperationFactory(char op) {
    OperationFactory* factory = (OperationFactory*)malloc(sizeof(OperationFactory));
    switch (op) {
        case '+':
            factory->operation = add;
            break;
        case '-':
            factory->operation = subtract;
            break;
        case '*':
            factory->operation = multiply;
            break;
        case '/':
            factory->operation = divide;
            break;
        default:
            printf("Error: Invalid operation\n");
            exit(1);
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    char operation = (char)(rand() % 4 + 43); // +, -, *, /
    int a = rand() % 100;
    int b = rand() % 100;

    OperationFactory* factory = getOperationFactory(operation);
    factory->operation(a, b);

    free(factory);
    return 0;
}