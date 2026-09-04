#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

// Singleton instance
static int *instance = NULL;

// Function to create an instance of the Singleton
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100; // Initialize with a random value
    }
    return instance;
}

// Function to delete the instance of the Singleton
void deleteInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0)); // Seed for random number generation

    int* myInstance = getInstance();
    printf("Singleton instance value: %d\n", *myInstance);

    deleteInstance();

    return 0;
}