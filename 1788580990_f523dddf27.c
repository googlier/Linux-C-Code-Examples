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
    if (instance == NULL && MAX_INSTANCE > 0) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Problem: Implement a function to calculate the factorial of a number using a loop

int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int num = rand() % 10;
    printf("Factorial of %d = %d\n", num, factorial(num));
    return 0;
}