#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Ensures a class has only one instance and provides a global point of access to it.

// Singleton instance
static int* sharedResource = NULL;

// Singleton function
int* getSharedResource() {
    if (sharedResource == NULL) {
        sharedResource = (int*)malloc(sizeof(int));
        *sharedResource = 0;
    }
    return sharedResource;
}

// Function to increment the shared resource
void incrementResource() {
    int* resource = getSharedResource();
    (*resource)++;
}

// Function to decrement the shared resource
void decrementResource() {
    int* resource = getSharedResource();
    if (*resource > 0) {
        (*resource)--;
    }
}

// Function to print the current value of the shared resource
void printResource() {
    int* resource = getSharedResource();
    printf("Current Resource Value: %d\n", *resource);
}

int main() {
    srand(time(NULL));

    // Simulate incrementing and decrementing the shared resource
    for (int i = 0; i < 10; i++) {
        if (rand() % 2 == 0) {
            incrementResource();
        } else {
            decrementResource();
        }
        printResource();
    }

    // Free the allocated memory
    free(sharedResource);
    sharedResource = NULL;

    return 0;
}