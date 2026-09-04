#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define MAX_VALUE 100

// Singleton Structure
typedef struct {
    int value;
    int (*generate_random)(void);
} RandomGenerator;

// Singleton Instance
RandomGenerator* rng_instance = NULL;

// Function to generate random number
int generate_random_number() {
    return rand() % MAX_VALUE;
}

// Singleton Initialization
RandomGenerator* get_random_generator() {
    if (rng_instance == NULL) {
        rng_instance = (RandomGenerator*)malloc(sizeof(RandomGenerator));
        rng_instance->value = 0;
        rng_instance->generate_random = generate_random_number;
    }
    return rng_instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    RandomGenerator* rng = get_random_generator();

    // Generate a random number
    rng->value = rng->generate_random();

    printf("Random Number: %d\n", rng->value);

    // Clean up
    free(rng_instance);

    return 0;
}