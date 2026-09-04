#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function that calculates the nth Fibonacci number using the Singleton Design Pattern
int fibonacci(int n) {
    static Singleton* fibSingleton = getInstance();
    if (n <= 1) {
        return n;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1; // Random number between 1 and 10
    printf("Fibonacci number at position %d is: %d\n", n, fibonacci(n));
    destroyInstance();
    return 0;
}