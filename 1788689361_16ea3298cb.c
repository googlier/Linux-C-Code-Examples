#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* createArray(int size) {
    return malloc(size * sizeof(int));
}

void populateArray(void* array, int size) {
    int* intArray = (int*)array;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        intArray[i] = rand() % 100;
    }
}

void printArray(void* array, int size) {
    int* intArray = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", intArray[i]);
    }
    printf("\n");
}

void* filterArray(void* array, int size, int threshold) {
    int* intArray = (int*)array;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (intArray[i] > threshold) {
            count++;
        }
    }
    int* filteredArray = createArray(count);
    int j = 0;
    for (int i = 0; i < size; i++) {
        if (intArray[i] > threshold) {
            filteredArray[j++] = intArray[i];
        }
    }
    return filteredArray;
}

int main() {
    void* array = createArray(SIZE);
    populateArray(array, SIZE);
    printf("Original Array: ");
    printArray(array, SIZE);

    int threshold = 50;
    void* filteredArray = filterArray(array, SIZE, threshold);
    printf("Filtered Array (threshold > %d): ", threshold);
    printArray(filteredArray, SIZE);

    free(array);
    free(filteredArray);
    return 0;
}