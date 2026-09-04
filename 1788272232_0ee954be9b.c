#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a Singleton pattern to ensure that a class has only one instance

// Singleton structure
typedef struct {
    int data;
} Singleton;

// Function to get the instance of Singleton
Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Main function
int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Instance 1 data: %d\n", instance1->data);
    printf("Instance 2 data: %d\n", instance2->data);

    return 0;
}