#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton Class
typedef struct {
    int value;
} Singleton;

// Singleton Instance
Singleton* singleton_instance = NULL;

// Singleton Constructor
Singleton* singleton_get_instance(int value) {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = value;
    }
    return singleton_instance;
}

// Function to Generate Random Number
int generate_random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Main Function
int main() {
    srand(time(NULL)); // Seed for Random Number Generator

    // Generate a Random Value
    int random_value = generate_random_number(1, 100);

    // Create Singleton Instance with Random Value
    Singleton* instance = singleton_get_instance(random_value);

    // Print the Singleton Instance Value
    printf("Singleton Value: %d\n", instance->value);

    return 0;
}