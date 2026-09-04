#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton Pattern Structure
typedef struct {
    int data;
} Singleton;

// Singleton instance
static Singleton *instance = NULL;

// Function to get the singleton instance
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Random data initialization
    }
    return instance;
}

// Main function to demonstrate Singleton Pattern
int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Data in s1: %d\n", s1->data);
    printf("Data in s2: %d\n", s2->data);

    if (s1 == s2) {
        printf("Singleton pattern is working correctly.\n");
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }

    return 0;
}