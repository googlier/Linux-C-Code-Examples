#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
static int* sharedResource = NULL;

int* getSharedResource() {
    if (sharedResource == NULL) {
        sharedResource = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (sharedResource == NULL) {
            return NULL;
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedResource[i] = rand() % 100;
        }
    }
    return sharedResource;
}

// Problem: Implement a function to find the maximum element in a shared resource array
int findMaxInSharedResource() {
    int* resource = getSharedResource();
    if (resource == NULL) {
        return -1;
    }
    int max = resource[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (resource[i] > max) {
            max = resource[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int max = findMaxInSharedResource();
    if (max != -1) {
        printf("Maximum element in shared resource: %d\n", max);
    } else {
        printf("Failed to access shared resource\n");
    }
    return 0;
}