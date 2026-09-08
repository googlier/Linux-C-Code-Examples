#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        instance.value = rand();
    }
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int, int);

void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

void multiply(int a, int b) {
    printf("Multiply: %d * %d = %d\n", a, b, a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        printf("Divide: %d / %d = %.2f\n", a, b, (float)a / b);
    } else {
        printf("Divide by zero error\n");
    }
}

// Context
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void execute(Context* context, int a, int b) {
    context->strategy(a, b);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Context context;
    int num1 = rand() % 100;
    int num2 = rand() % 100;

    setStrategy(&context, add);
    execute(&context, num1, num2);

    setStrategy(&context, subtract);
    execute(&context, num1, num2);

    setStrategy(&context, multiply);
    execute(&context, num1, num2);

    setStrategy(&context, divide);
    execute(&context, num1, num2);

    return 0;
}