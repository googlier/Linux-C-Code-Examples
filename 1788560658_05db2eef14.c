#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITERATIONS 1000

// Singleton instance
static int* sharedResource = NULL;

// Singleton initialization
int* getInstance() {
    if (sharedResource == NULL) {
        sharedResource = (int*)malloc(sizeof(int));
        *sharedResource = rand() % 100;
    }
    return sharedResource;
}

// Function to simulate resource access
void accessResource() {
    int* resource = getInstance();
    printf("Accessed resource: %d\n", *resource);
}

int main() {
    srand(time(0)); // Seed for random number generation

    // Simulate multiple accesses to the shared resource
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        accessResource();
    }

    // Free the allocated memory
    free(sharedResource);

    return 0;
}