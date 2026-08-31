#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Define the Singleton structure
typedef struct {
    int value;
} Singleton;

// Static pointer to the single instance
static Singleton* instance = NULL;

// Function to get the single instance of Singleton
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Main function to demonstrate Singleton pattern
int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Value from s1: %d\n", s1->value);
    printf("Value from s2: %d\n", s2->value);

    if (s1 == s2) {
        printf("Both variables point to the same instance.\n");
    } else {
        printf("Variables point to different instances.\n");
    }

    return 0;
}