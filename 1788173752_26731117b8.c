#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton structure
typedef struct {
    int value;
} Singleton;

// Global pointer to the singleton instance
Singleton* singletonInstance = NULL;

// Function to get the singleton instance
Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        if (singletonInstance == NULL) {
            exit(1); // Handle memory allocation failure
        }
        singletonInstance->value = rand() % 100; // Initialize value with a random number
    }
    return singletonInstance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton* instance1 = getInstance();
    printf("Value from instance1: %d\n", instance1->value);

    Singleton* instance2 = getInstance();
    printf("Value from instance2: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Singleton pattern enforced\n");
    } else {
        printf("Singleton pattern violated\n");
    }

    // Clean up
    free(singletonInstance);

    return 0;
}