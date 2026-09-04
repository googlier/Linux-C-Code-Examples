#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Create a program that prints a random number between 1 and 100 only once per run.

// Singleton structure
typedef struct {
    int number;
    int initialized;
} RandomNumberGenerator;

RandomNumberGenerator* GetRandomNumberGenerator() {
    static RandomNumberGenerator instance = {0, 0};
    if (!instance.initialized) {
        srand(time(NULL));
        instance.number = rand() % 100 + 1;
        instance.initialized = 1;
    }
    return &instance;
}

int main() {
    RandomNumberGenerator* rng = GetRandomNumberGenerator();
    printf("Random Number: %d\n", rng->number);
    return 0;
}