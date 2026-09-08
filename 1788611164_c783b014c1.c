#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance.value = rand();
        instanceCount++;
        return &instance;
    }
    return NULL;
}

// Problem: Generate a program that calculates the factorial of a number using a Singleton pattern

int factorial(int n) {
    if (n == 0 || n == 1) return 1;
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    if (instance != NULL) {
        int number = instance->value % 10 + 1;
        printf("The factorial of %d is %d\n", number, factorial(number));
    } else {
        printf("Failed to get Singleton instance\n");
    }
    return 0;
}