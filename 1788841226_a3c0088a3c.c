#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

// Singleton instance
static int* instance = NULL;

// Function to get the Singleton instance
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100; // Random number initialization
    }
    return instance;
}

// Function to release the Singleton instance
void releaseInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0)); // Seed for random number generation

    // Get the Singleton instance
    int* singletonValue = getInstance();
    printf("Singleton value: %d\n", *singletonValue);

    // Release the Singleton instance
    releaseInstance();

    return 0;
}