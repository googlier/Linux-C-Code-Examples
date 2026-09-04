#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton structure
typedef struct {
    int value;
} Singleton;

// Instance pointer
Singleton *instance = NULL;

// Singleton instance creation function
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

// Main function
int main() {
    srand(time(0)); // Seed for random number generation

    // Get singleton instance
    Singleton *singletonInstance = getInstance();

    // Print the value from the singleton instance
    printf("Singleton value: %d\n", singletonInstance->value);

    return 0;
}