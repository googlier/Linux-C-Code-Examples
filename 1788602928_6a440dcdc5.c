#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton struct
typedef struct {
    int data;
} Singleton;

// Get instance of Singleton
Singleton* getSingleton() {
    static Singleton instance;
    instance.data = rand() % 100; // Initialize data randomly
    return &instance;
}

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator

    // Get Singleton instance
    Singleton* singleton = getSingleton();

    // Print Singleton data
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}