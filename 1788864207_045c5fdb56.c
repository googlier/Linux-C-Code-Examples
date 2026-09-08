#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUM 100

typedef struct {
    int value;
    int (*generateRandom)();
} RandomNumberGenerator;

RandomNumberGenerator* getInstance() {
    static RandomNumberGenerator instance;
    if (instance.value == 0) {
        instance.generateRandom = &generateRandom;
    }
    return &instance;
}

int generateRandom() {
    static RandomNumberGenerator* instance = getInstance();
    if (instance->value == 0) {
        srand(time(NULL));
        instance->value = rand() % MAX_NUM;
    }
    return instance->value;
}

// Problem: Implement a function to calculate the factorial of a number using a Singleton pattern

int factorial(int n) {
    if (n == 0) return 1;
    return n * generateRandom();
}

int main() {
    int num = 5;
    printf("Factorial of %d is %d\n", num, factorial(num));
    return 0;
}