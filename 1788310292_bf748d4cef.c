#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design pattern: Singleton
// Ensure a class has only one instance, and provide a global point of access to it.

// Singleton struct
typedef struct {
    int value;
} Singleton;

// Global instance
Singleton* instance = NULL;

// Get instance function
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Initialize with a random value
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Get instance of Singleton
    Singleton* singletonInstance = getInstance();

    // Print value from singleton instance
    printf("Singleton Value: %d\n", singletonInstance->value);

    return 0;
}