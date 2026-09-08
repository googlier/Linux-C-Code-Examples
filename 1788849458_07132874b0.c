#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a function to generate a random number between two values

// Singleton instance
static int* random_instance = NULL;

// Singleton function to get the random number generator instance
int* get_random_instance(int min, int max) {
    if(random_instance == NULL) {
        random_instance = malloc(sizeof(int));
        *random_instance = min;
    }
    return random_instance;
}

// Function to generate a random number within the range
int generate_random_number(int min, int max) {
    int* instance = get_random_instance(min, max);
    *instance = (*instance % (max - min + 1)) + min;
    return *instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    int min = 1, max = 100;
    int random_number = generate_random_number(min, max);
    printf("Random Number: %d\n", random_number);
    return 0;
}