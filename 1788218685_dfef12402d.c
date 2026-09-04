#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* generateRandomArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int* selectionSort(int* array, int size) {
    int* sortedArray = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        sortedArray[i] = array[i];
    }
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (sortedArray[j] < sortedArray[minIndex]) {
                minIndex = j;
            }
        }
        int temp = sortedArray[minIndex];
        sortedArray[minIndex] = sortedArray[i];
        sortedArray[i] = temp;
    }
    return sortedArray;
}

int main() {
    int size = SIZE;
    int* array = generateRandomArray(size);
    printf("Original Array:\n");
    printArray(array, size);
    int* sortedArray = selectionSort(array, size);
    printf("Sorted Array:\n");
    printArray(sortedArray, size);
    free(array);
    free(sortedArray);
    return 0;
}