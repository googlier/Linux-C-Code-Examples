#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function to calculate the nth Fibonacci number using a Singleton class

int fibonacci(int n) {
    if (n <= 1) return n;
    struct Singleton* fibInstance = getInstance();
    int result = fibInstance->data;
    freeInstance();
    return result;
}

int main() {
    srand(time(NULL));
    printf("Fibonacci(10): %d\n", fibonacci(10));
    return 0;
}