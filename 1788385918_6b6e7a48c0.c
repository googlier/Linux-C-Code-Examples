#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation

// Define the Singleton structure
typedef struct Singleton {
    int value;
} Singleton;

// Declare the Singleton instance
static Singleton *instance = NULL;

// Singleton instance creation function
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Initialize with a random value
    }
    return instance;
}

// Function to get the value from the Singleton
int getSingletonValue() {
    return getInstance()->value;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Get the Singleton instance and print its value
    printf("Singleton Value: %d\n", getSingletonValue());

    return 0;
}