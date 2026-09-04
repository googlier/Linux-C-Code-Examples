#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Create a program that generates a random number and ensures only one instance of a number generator is used.

// Singleton struct
typedef struct {
    int value;
} Singleton;

// Function to get instance of Singleton
Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % 100; // Generate a random number between 0 and 99
        initialized = 1;
    }
    return &instance;
}

int main() {
    Singleton* instance = getInstance();
    printf("Random Number: %d\n", instance->value);
    return 0;
}