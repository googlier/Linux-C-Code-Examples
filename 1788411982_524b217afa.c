#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getData)(struct Singleton*);
    void (*setData)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.getData = &getData;
        instance.setData = &setData;
        initialized = 1;
    }
    return &instance;
}

int getData(Singleton* instance) {
    return instance->data;
}

void setData(Singleton* instance, int value) {
    instance->data = value;
}

// Problem: Implement a function to generate and print the nth Fibonacci number using the Singleton design pattern.

void printFibonacci(int n) {
    Singleton* singleton = getInstance();
    int a = 0, b = 1, c;
    for (int i = 0; i < n; i++) {
        c = a + b;
        a = b;
        b = c;
        singleton->setData(singleton, c);
    }
    printf("Fibonacci number at position %d is %d\n", n, singleton->getData(singleton));
}

int main() {
    srand(time(0));
    int n = rand() % 20 + 1;
    printFibonacci(n);
    return 0;
}