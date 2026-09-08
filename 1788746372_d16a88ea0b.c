#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Create a function that generates a random number between two integers using the Singleton design pattern.

typedef struct {
    int min;
    int max;
    int (*generateRandom)(int, int);
} RandomGenerator;

RandomGenerator* getInstance() {
    static RandomGenerator instance;
    static int initialized = 0;

    if (!initialized) {
        instance.min = 1;
        instance.max = 100;
        instance.generateRandom = (int (*)(int, int))rand;
        srand(time(0));
        initialized = 1;
    }

    return &instance;
}

int generateRandomNumber(int min, int max) {
    RandomGenerator* instance = getInstance();
    return instance->generateRandom(min, max);
}

int main() {
    int min = 50;
    int max = 150;
    int randomNumber = generateRandomNumber(min, max);
    printf("Random number between %d and %d is: %d\n", min, max, randomNumber);
    return 0;
}