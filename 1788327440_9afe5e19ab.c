#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance static_instance
#define GetSingletonInstance() (&SingletonInstance)

typedef struct {
    int value;
} Singleton;

Singleton* SingletonInstance = NULL;

Singleton* SingletonCreate() {
    if (SingletonInstance == NULL) {
        SingletonInstance = (Singleton*)malloc(sizeof(Singleton));
        SingletonInstance->value = 0;
    }
    return SingletonInstance;
}

void SingletonSetValue(int value) {
    Singleton* instance = GetSingletonInstance();
    instance->value = value;
}

int SingletonGetValue() {
    Singleton* instance = GetSingletonInstance();
    return instance->value;
}

// Problem: Implement a function to calculate the Fibonacci sequence up to n terms using the Singleton Design Pattern

void Fibonacci(int n) {
    Singleton* singleton = SingletonCreate();
    int a = 0, b = 1, c;
    printf("Fibonacci sequence up to %d terms: ", n);
    for (int i = 0; i < n; i++) {
        printf("%d ", a);
        c = a + b;
        SingletonSetValue(c);
        a = b;
        b = SingletonGetValue();
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1; // Random number between 1 and 10
    Fibonacci(n);
    return 0;
}