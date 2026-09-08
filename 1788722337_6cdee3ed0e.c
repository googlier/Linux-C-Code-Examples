#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* sharedResource = NULL;

int* getSharedResource() {
    if (sharedResource == NULL) {
        sharedResource = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        if (sharedResource == NULL) {
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedResource[i] = rand() % 100;
        }
    }
    return sharedResource;
}

void freeSharedResource() {
    if (sharedResource != NULL) {
        free(sharedResource);
        sharedResource = NULL;
    }
}

int main() {
    srand(time(NULL));

    int* resource = getSharedResource();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", resource[i]);
    }
    printf("\n");

    freeSharedResource();

    return 0;
}