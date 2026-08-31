#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Ensure a class has only one instance and provide a global point of access to it.

#define MAX_VALUE 100

// Singleton structure
typedef struct {
    int value;
} Singleton;

// Initialize the Singleton instance
Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % MAX_VALUE;
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Get the Singleton instance
    Singleton* singleton = getInstance();

    // Print the value from the Singleton instance
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}