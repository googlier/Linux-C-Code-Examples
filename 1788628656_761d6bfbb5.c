#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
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
        printf("Divide: %d / %d = %f\n", a, b, (float)a / b);
    } else {
        printf("Divide by zero error\n");
    }
}

// Context
struct Context {
    Strategy strategy;
};

void setStrategy(struct Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(struct Context* context, int a, int b) {
    context->strategy(a, b);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    struct Context context;
    int a = rand() % 10;
    int b = rand() % 10;

    setStrategy(&context, add);
    executeStrategy(&context, a, b);

    setStrategy(&context, subtract);
    executeStrategy(&context, a, b);

    setStrategy(&context, multiply);
    executeStrategy(&context, a, b);

    setStrategy(&context, divide);
    executeStrategy(&context, a, b);

    free(singleton);

    return 0;
}