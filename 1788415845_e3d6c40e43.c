#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        initialized = 1;
    }
    return &instance;
}

int getValue() {
    return getInstance()->value;
}

void setValue(int value) {
    getInstance()->value = value;
}

// Problem: Implement a function to calculate the factorial of a number using a singleton pattern

int factorial(int n) {
    if (n == 0 || n == 1) return 1;
    return n * factorial(n - 1);
}

int main() {
    srand(time(NULL));
    int num = rand() % 10; // Generate a random number between 0 and 9
    setValue(num);
    printf("Factorial of %d is %d\n", getValue(), factorial(getValue()));
    return 0;
}