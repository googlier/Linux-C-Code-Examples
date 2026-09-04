#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int *sharedResource = NULL;
static int initialized = 0;

int* getSingletonResource() {
    if (!initialized) {
        sharedResource = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedResource[i] = rand() % 100;
        }
        initialized = 1;
    }
    return sharedResource;
}

void freeSingletonResource() {
    if (sharedResource) {
        free(sharedResource);
        sharedResource = NULL;
        initialized = 0;
    }
}

int main() {
    srand(time(NULL));

    int *resource = getSingletonResource();
    printf("Initial values:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", resource[i]);
    }
    printf("\n");

    // Modify values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        resource[i] += 50;
    }

    printf("Modified values:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", resource[i]);
    }
    printf("\n");

    freeSingletonResource();

    return 0;
}