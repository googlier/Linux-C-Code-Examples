#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton instance
static int* instance = NULL;

// Singleton method
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generation

    int* value = getInstance();
    printf("Random value: %d\n", *value);

    free(instance); // Free allocated memory

    return 0;
}