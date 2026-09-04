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
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.increment = &increment;
        initialized = 1;
    }
    return &instance;
}

int increment() {
    Singleton* instance = getInstance();
    instance->value++;
    return instance->value;
}

// Problem: Implement a function that generates a random number between 1 and 100 and increments it using the Singleton pattern.

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    int result = increment();
    printf("Random Number: %d\n", randomNumber);
    printf("Incremented Value: %d\n", result);
    return 0;
}