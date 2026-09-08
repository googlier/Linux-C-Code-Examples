#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define INSTANCE

typedef struct Singleton {
    INSTANCE struct Singleton *instance;
    int value;
} Singleton;

INSTANCE Singleton *Singleton::instance = NULL;

Singleton* Singleton::getInstance(int value) {
    if(instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = value;
    }
    return instance;
}

// Problem: Create a function to find the nth Fibonacci number using the Singleton pattern

int fibonacci(int n) {
    Singleton *fib = Singleton::getInstance(0);
    int a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
        fib->value = c;
    }
    return fib->value;
}

int main() {
    int n = 10; // Change this value to find a different Fibonacci number
    printf("Fibonacci number at position %d is %d\n", n, fibonacci(n));
    return 0;
}