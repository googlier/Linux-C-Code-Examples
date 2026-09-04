#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton struct
typedef struct {
    int data;
} Singleton;

// Singleton instance
static Singleton *instance = NULL;

// Function to get the Singleton instance
Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize with random data
    }
    return instance;
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator

    Singleton *singleton = getSingletonInstance();
    printf("Data: %d\n", singleton->data);

    return 0;
}