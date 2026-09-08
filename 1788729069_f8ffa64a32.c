#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *inst[MAX_INSTANCES];
    if (inst[value % MAX_INSTANCES] == NULL) {
        inst[value % MAX_INSTANCES] = (Singleton*)malloc(sizeof(Singleton));
        inst[value % MAX_INSTANCES]->data = value;
        inst[value % MAX_INSTANCES]->instance = inst[value % MAX_INSTANCES];
    }
    return inst[value % MAX_INSTANCES];
}

// Problem: Implement a function to calculate the nth Fibonacci number using a Singleton pattern

int fibonacci(int n) {
    Singleton* fibInstance = getInstance(n);
    if (n <= 1) {
        fibInstance->data = n;
        return n;
    } else {
        int result = fibonacci(n - 1) + fibonacci(n - 2);
        fibInstance->data = result;
        return result;
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1; // Random number between 1 and 10
    printf("Fibonacci number at position %d is %d\n", n, fibonacci(n));
    return 0;
}