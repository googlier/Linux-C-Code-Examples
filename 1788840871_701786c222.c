#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static int* sharedArray = NULL;

int* getSharedArray() {
    if (sharedArray == NULL) {
        sharedArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (sharedArray == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedArray[i] = rand() % 100;
        }
    }
    return sharedArray;
}

void freeSharedArray() {
    if (sharedArray != NULL) {
        free(sharedArray);
        sharedArray = NULL;
    }
}

int main() {
    int* array = getSharedArray();
    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }
    printf("Sum of array elements: %d\n", sum);
    freeSharedArray();
    return 0;
}