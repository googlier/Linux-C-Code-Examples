#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design Pattern: Singleton
static int* sharedArray = NULL;
static int sharedArraySize = 0;

int* getSharedArray() {
    if (sharedArray == NULL) {
        srand(time(NULL));
        sharedArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedArray[i] = rand() % 1000;
        }
        sharedArraySize = ARRAY_SIZE;
    }
    return sharedArray;
}

int getSharedArraySize() {
    return sharedArraySize;
}

// Function to find the largest element in the shared array
int findLargestElement() {
    int* array = getSharedArray();
    int max = array[0];
    for (int i = 1; i < getSharedArraySize(); i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

int main() {
    printf("Largest element in the shared array: %d\n", findLargestElement());
    return 0;
}