#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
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
        printf("Result: %f\n", (float)a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

int main() {
    srand(time(0));
    int randomOperation = rand() % 4;

    Operation operations[4] = {add, subtract, multiply, divide};
    operations[randomOperation](5, 3);

    Singleton* instance = getInstance();
    instance->value = 42;
    printf("Singleton value: %d\n", instance->value);

    return 0;
}