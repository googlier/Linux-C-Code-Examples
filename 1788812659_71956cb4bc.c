#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define MAX_NUM 100

// Singleton structure
typedef struct {
    int data;
    int (*generateRandom)(void);
} RandomGenerator;

// Singleton instance
RandomGenerator* randomGeneratorInstance = NULL;

// Function to create a new instance of RandomGenerator
RandomGenerator* createRandomGenerator() {
    if (randomGeneratorInstance == NULL) {
        randomGeneratorInstance = (RandomGenerator*)malloc(sizeof(RandomGenerator));
        randomGeneratorInstance->data = 0;
        randomGeneratorInstance->generateRandom = &generateRandom;
    }
    return randomGeneratorInstance;
}

// Function to generate random number
int generateRandom() {
    return rand() % MAX_NUM;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    RandomGenerator* generator = createRandomGenerator();

    for (int i = 0; i < 5; i++) {
        generator->data = generator->generateRandom();
        printf("Random number %d: %d\n", i + 1, generator->data);
    }

    free(generator);

    return 0;
}