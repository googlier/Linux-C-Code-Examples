#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance pointer
static struct Singleton* instance = NULL;

// Singleton structure
struct Singleton {
    int data;
};

// Function to get the instance of Singleton
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL; // Memory allocation failed
        }
        instance->data = rand() % 100; // Initialize data with a random number
    }
    return instance;
}

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generation

    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();

    printf("Data in s1: %d\n", s1->data);
    printf("Data in s2: %d\n", s2->data);

    if (s1 == s2) {
        printf("s1 and s2 are the same instance\n");
    } else {
        printf("s1 and s2 are different instances\n");
    }

    free(instance); // Clean up memory
    return 0;
}