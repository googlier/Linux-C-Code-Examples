#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton instance
static int* sharedResource = NULL;

// Function to initialize the Singleton instance
int* getInstance() {
    if (sharedResource == NULL) {
        sharedResource = (int*)malloc(sizeof(int));
        *sharedResource = 0;
    }
    return sharedResource;
}

// Function to increment the value of the Singleton instance
void incrementValue() {
    int* resource = getInstance();
    (*resource)++;
}

// Function to print the value of the Singleton instance
void printValue() {
    int* resource = getInstance();
    printf("Value: %d\n", *resource);
}

int main() {
    srand(time(NULL));

    int operations = rand() % 10 + 1;

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            incrementValue();
        } else {
            printValue();
        }
    }

    free(sharedResource);

    return 0;
}