#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int *uniqueInstance;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCES) {
        instance.instanceCount++;
        instance.uniqueInstance = &instance.value;
    }
    return &instance;
}

// Problem: Implement a function to find the nth Fibonacci number using dynamic programming

int fibonacci(int n) {
    static int *memo = NULL;
    if (memo == NULL) {
        memo = (int *)malloc((n + 1) * sizeof(int));
        if (memo == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i <= n; i++) {
            memo[i] = -1;
        }
    }

    if (n <= 1) {
        return n;
    }

    if (memo[n] != -1) {
        return memo[n];
    }

    memo[n] = fibonacci(n - 1) + fibonacci(n - 2);
    return memo[n];
}

int main() {
    srand(time(NULL));
    int n = rand() % 20;
    printf("Fibonacci number at position %d is %d\n", n, fibonacci(n));
    return 0;
}