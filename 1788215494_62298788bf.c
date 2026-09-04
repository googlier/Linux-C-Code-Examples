#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Strategy Design Pattern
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
        printf("Result: %d\n", a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

// Context
typedef struct {
    Operation operation;
} Context;

void setOperation(Context* context, Operation operation) {
    context->operation = operation;
}

void execute(Context* context, int a, int b) {
    context->operation(a, b);
}

int main() {
    srand(time(0));

    Singleton* singletonInstance = getInstance();
    setValue(singletonInstance, 42);

    printf("Singleton Value: %d\n", getValue(singletonInstance));

    int num1 = rand() % ARRAY_SIZE;
    int num2 = rand() % ARRAY_SIZE;

    printf("Random Numbers: %d, %d\n", num1, num2);

    Context context;
    Operation operations[] = {add, subtract, multiply, divide};
    int operationIndex = rand() % 4;

    setOperation(&context, operations[operationIndex]);
    execute(&context, num1, num2);

    return 0;
}