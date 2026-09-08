#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*increment)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.increment == NULL) {
        instance.value = 0;
        instance.increment = &increment;
    }
    return &instance;
}

int increment() {
    Singleton* instance = getInstance();
    instance->value++;
    return instance->value;
}

// Problem: Implement a program that generates random numbers and finds the maximum number among them using the Singleton Design Pattern.

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();

    int max = 0;
    int count = 10; // Number of random numbers

    for (int i = 0; i < count; i++) {
        int num = rand() % 100;
        printf("Random Number %d: %d\n", i + 1, num);
        if (num > max) {
            max = num;
        }
    }

    printf("Maximum Number: %d\n", max);
    printf("Incremented Value: %d\n", instance->increment());

    return 0;
}