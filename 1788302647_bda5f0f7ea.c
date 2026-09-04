#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef void (*Operation)(int);

void add(int a, int b) {
    printf("Result: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Result: %d - %d = %d\n", a, b, a - b);
}

void multiply(int a, int b) {
    printf("Result: %d * %d = %d\n", a, b, a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        printf("Result: %d / %d = %f\n", a, b, (float)a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Operation operations[] = {add, subtract, multiply, divide};
    int num = rand() % 4;

    operations[num](singletonInstance->value, rand() % 100);

    return 0;
}