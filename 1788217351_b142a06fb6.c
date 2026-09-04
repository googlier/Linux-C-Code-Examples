#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* sharedResource = NULL;
static int sharedResourceInit = 0;

int* GetSharedResource() {
    if (sharedResourceInit == 0) {
        sharedResource = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedResource[i] = rand() % 100;
        }
        sharedResourceInit = 1;
    }
    return sharedResource;
}

int main() {
    srand(time(NULL));
    int* resource = GetSharedResource();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Element %d: %d\n", i, resource[i]);
    }
    free(resource);
    return 0;
}