#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Function to generate random numbers
int random_number() {
    return rand() % 100;
}

int main() {
    srand(time(NULL));

    // Using Singleton pattern to ensure only one instance is created
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);

    // Generate and print a random number
    int randNum = random_number();
    printf("Random Number: %d\n", randNum);

    return 0;
}