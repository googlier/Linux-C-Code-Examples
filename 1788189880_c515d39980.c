#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance;
    return &instance;
}

int main() {
    srand(time(0));

    // Create a random array
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Get the Singleton instance
    Singleton* singleton = SingletonGetInstance();
    singleton->value = 0;

    // Calculate the sum of the array and store it in the Singleton instance
    for (int i = 0; i < ARRAY_SIZE; i++) {
        singleton->value += array[i];
    }

    // Print the sum
    printf("Sum of array elements: %d\n", singleton->value);

    return 0;
}