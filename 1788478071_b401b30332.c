#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
static int* sharedResource = NULL;

int* getInstance() {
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

void freeInstance() {
    if (sharedResource != NULL) {
        free(sharedResource);
        sharedResource = NULL;
    }
}

// Strategy Pattern
typedef void (*Strategy)(int*);

void bubbleSort(int* arr) {
    int n = ARRAY_SIZE;
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void quickSort(int* arr) {
    // Implementation of quick sort
}

Strategy getStrategy(const char* algorithm) {
    if (strcmp(algorithm, "bubble") == 0) {
        return bubbleSort;
    } else if (strcmp(algorithm, "quick") == 0) {
        return quickSort;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int* instance = getInstance();
    if (instance == NULL) {
        fprintf(stderr, "Failed to get instance\n");
        return 1;
    }

    Strategy sortStrategy = getStrategy("bubble");
    if (sortStrategy == NULL) {
        fprintf(stderr, "Invalid sorting algorithm\n");
        freeInstance();
        return 1;
    }

    sortStrategy(instance);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance[i]);
    }
    printf("\n");

    freeInstance();
    return 0;
}