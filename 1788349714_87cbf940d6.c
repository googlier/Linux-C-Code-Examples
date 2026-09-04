#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
        instance_count++;
    }

    return instance;
}

void freeInstance() {
    Singleton* instance = getInstance(0);
    free(instance);
}

// Problem: Implement a function to find the Nth Fibonacci number using a Singleton pattern

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }

    Singleton* instance = getInstance(0);
    int a = 0, b = 1, c;

    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;

        if (i == n) {
            instance->data = c;
        }
    }

    return instance->data;
}

int main() {
    srand(time(NULL));
    int n = rand() % 20 + 1; // Random number between 1 and 20
    int result = fibonacci(n);
    printf("The %dth Fibonacci number is: %d\n", n, result);
    freeInstance();
    return 0;
}