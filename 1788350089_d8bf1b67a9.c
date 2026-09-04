#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static int* sharedResource = NULL;
static int resourceInitialized = 0;

int* getSharedResource() {
    if (!resourceInitialized) {
        sharedResource = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (!sharedResource) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedResource[i] = rand() % 100;
        }
        resourceInitialized = 1;
    }
    return sharedResource;
}

void freeSharedResource() {
    if (resourceInitialized) {
        free(sharedResource);
        sharedResource = NULL;
        resourceInitialized = 0;
    }
}

int main() {
    srand(time(0));
    int* resource = getSharedResource();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", resource[i]);
    }
    printf("\n");
    freeSharedResource();
    return 0;
}