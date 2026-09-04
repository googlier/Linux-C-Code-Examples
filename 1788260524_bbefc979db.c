#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
    int (*add)(int, int);
    int (*getCount)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        instance.add = (int (*)(int, int))add;
        instance.getCount = (int (*)())getCount;
        instance.count = 0;
    }
    return &instance;
}

int add(int a, int b) {
    return a + b;
}

int getCount() {
    return getInstance()->count;
}

// Problem: Implement a function to calculate the factorial of a number using recursion
int factorial(int n) {
    if (n == 0)
        return 1;
    return n * factorial(n - 1);
}

int main() {
    Singleton* instance = getInstance();
    instance->data[instance->count++] = factorial(5);
    printf("Factorial of 5 is: %d\n", instance->data[0]);
    return 0;
}