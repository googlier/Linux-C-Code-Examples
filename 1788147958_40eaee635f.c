#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Problem: Implement a function to calculate the factorial of a number using a singleton pattern to store intermediate results

int factorial(int n) {
    if (n == 0) return 1;
    Singleton* singleton = getInstance();
    if (n <= singleton->value) {
        return singleton->value * (n - 1);
    } else {
        singleton->value = n;
        return n * factorial(n - 1);
    }
}

int main() {
    srand(time(NULL));
    int num = rand() % 10 + 1;
    printf("Factorial of %d is %d\n", num, factorial(num));
    return 0;
}