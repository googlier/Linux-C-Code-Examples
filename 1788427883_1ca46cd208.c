#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance.data = rand();
        instanceCount++;
        return &instance;
    }
    return NULL;
}

// Problem: Implement a function to generate Fibonacci numbers using the Singleton Design Pattern

void generateFibonacci(int n) {
    Singleton* fib = getInstance();
    if (fib == NULL) {
        printf("Cannot generate Fibonacci numbers: Only one instance allowed\n");
        return;
    }

    int a = 0, b = 1, c;
    printf("%d ", a);
    printf("%d ", b);
    for (int i = 3; i <= n; i++) {
        c = a + b;
        printf("%d ", c);
        a = b;
        b = c;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    generateFibonacci(10);
    return 0;
}