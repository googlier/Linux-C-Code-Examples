#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int* generateRandomArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }
    return array;
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int* sortArray(int* array, int size) {
    int* sortedArray = (int*)malloc(size * sizeof(int));
    if (sortedArray == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    for (int i = 0; i < size; i++) {
        sortedArray[i] = array[i];
    }
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (sortedArray[j] > sortedArray[j + 1]) {
                int temp = sortedArray[j];
                sortedArray[j] = sortedArray[j + 1];
                sortedArray[j + 1] = temp;
            }
        }
    }
    return sortedArray;
}

int main() {
    int* array = generateRandomArray(ARRAY_SIZE);
    printf("Original Array:\n");
    printArray(array, ARRAY_SIZE);

    int* sortedArray = sortArray(array, ARRAY_SIZE);
    printf("Sorted Array:\n");
    printArray(sortedArray, ARRAY_SIZE);

    free(array);
    free(sortedArray);

    return 0;
}