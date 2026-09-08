#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton instance
static int* instance = NULL;

// Function to get the singleton instance
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100; // Initialize with a random value
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    int* singletonInstance = getInstance();
    printf("Singleton instance value: %d\n", *singletonInstance);
    return 0;
}