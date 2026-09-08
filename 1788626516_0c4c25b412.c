#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Define the Singleton struct
typedef struct {
    int value;
} Singleton;

// Static pointer to the Singleton instance
static Singleton *instance = NULL;

// Singleton instance creation function
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

// Function to print the value of the Singleton instance
void printSingletonValue() {
    Singleton *singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);
}

int main() {
    srand(time(0)); // Seed the random number generator

    // Create the Singleton instance and print its value
    printSingletonValue();

    return 0;
}