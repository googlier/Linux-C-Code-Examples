#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void setValue(int value) {
    Singleton* instance = getInstance();
    instance->value = value;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->value;
}

// Problem: Implement a function to find the nth Fibonacci number using a Singleton pattern to ensure only one Fibonacci calculator is used throughout the program.

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    int a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        setValue(c);
        a = b;
        b = c;
    }
    return getValue();
}

int main() {
    srand(time(NULL));
    int n = 10; // Change this value to find a different Fibonacci number
    printf("Fibonacci number at position %d is %d\n", n, fibonacci(n));
    return 0;
}