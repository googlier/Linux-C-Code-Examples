#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton instance
static int* uniqueInstance = NULL;

// Create Singleton instance
int* getInstance() {
    if (uniqueInstance == NULL) {
        uniqueInstance = (int*)malloc(sizeof(int));
        *uniqueInstance = rand() % 100; // Initialize with a random number
    }
    return uniqueInstance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Get Singleton instance
    int* instance1 = getInstance();
    int* instance2 = getInstance();

    // Check if both instances are the same
    if (instance1 == instance2) {
        printf("Singleton pattern works. Instance value: %d\n", *instance1);
    } else {
        printf("Singleton pattern failed.\n");
    }

    return 0;
}