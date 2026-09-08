#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*addValue)(struct Singleton*, int);
    int (*getValue)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.addValue == NULL) {
        instance.addValue = (int (*)(struct Singleton*, int))malloc(sizeof(int (*)(struct Singleton*, int)));
        instance.getValue = (int (*)(struct Singleton*))malloc(sizeof(int (*)(struct Singleton*)));
        *instance.addValue = (int (*)(struct Singleton*, int))addValue;
        *instance.getValue = (int (*)(struct Singleton*))getValue;
    }
    return &instance;
}

int addValue(Singleton* instance, int value) {
    instance->value += value;
    return instance->value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Problem: Implement a function to calculate the factorial of a number using a singleton design pattern
int factorial(int n) {
    if (n == 0) return 1;
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    srand(time(NULL));
    int number = rand() % 10 + 1;
    Singleton* instance = getInstance();
    int factorialValue = addValue(instance, factorial(number));
    printf("Factorial of %d is %d\n", number, factorialValue);
    return 0;
}