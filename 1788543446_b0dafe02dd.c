#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instanceCount++;
    }
    return instance;
}

void destroyInstance() {
    static Singleton* instance = getInstance();
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function to calculate the nth Fibonacci number using a Singleton pattern to store intermediate results for optimization.

int fibonacci(int n) {
    static int* cache = NULL;
    if (cache == NULL) {
        cache = (int*)malloc((n + 1) * sizeof(int));
        cache[0] = 0;
        cache[1] = 1;
    }
    if (n <= 1) {
        return n;
    }
    if (cache[n] != 0) {
        return cache[n];
    }
    cache[n] = fibonacci(n - 1) + fibonacci(n - 2);
    return cache[n];
}

int main() {
    srand(time(NULL));
    int n = rand() % 20;
    printf("Fibonacci number at position %d is %d\n", n, fibonacci(n));
    destroyInstance();
    return 0;
}