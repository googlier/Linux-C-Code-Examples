#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

// Singleton instance
static int* instance = NULL;

// Function to create an instance of the Singleton
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100; // Initialize with a random value
    }
    return instance;
}

// Function to get the value from the Singleton instance
int getInstanceValue() {
    if (instance != NULL) {
        return *instance;
    } else {
        return -1; // Return -1 if instance is not created yet
    }
}

// Main function to demonstrate Singleton Pattern
int main() {
    srand(time(0)); // Seed the random number generator

    // Get the instance of Singleton
    int* singletonInstance = getInstance();

    // Get and print the value from the Singleton instance
    printf("Singleton instance value: %d\n", getInstanceValue());

    // Free the allocated memory
    free(singletonInstance);

    return 0;
}