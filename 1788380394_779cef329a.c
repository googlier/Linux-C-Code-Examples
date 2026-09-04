#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* sharedResource = NULL;

int* getSharedResource() {
    if (sharedResource == NULL) {
        sharedResource = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (sharedResource == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedResource[i] = rand() % 100;
        }
    }
    return sharedResource;
}

int main() {
    int* resource = getSharedResource();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", resource[i]);
    }
    free(resource);
    return 0;
}