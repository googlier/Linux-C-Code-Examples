#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
static int* sharedResource = NULL;

int* getSharedResource() {
    if (sharedResource == NULL) {
        sharedResource = (int*)malloc(SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            sharedResource[i] = rand() % 100;
        }
    }
    return sharedResource;
}

int main() {
    int* resource = getSharedResource();
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", resource[i]);
    }
    printf("\n");
    return 0;
}