#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

// Singleton instance
static int* instance = NULL;

// Singleton function
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

// Main function
int main() {
    srand(time(0)); // Seed the random number generator

    // Get instance of Singleton
    int* value1 = getInstance();
    printf("Value from Singleton: %d\n", *value1);

    // Get instance of Singleton again
    int* value2 = getInstance();
    printf("Value from Singleton: %d\n", *value2);

    // Check if both instances are the same
    if (value1 == value2) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }

    // Free the memory
    free(instance);

    return 0;
}