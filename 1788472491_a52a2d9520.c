#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int *generateRandomArray(int size) {
    int *array = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX;
    }
    return array;
}

void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void insertionSort(int *array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j = j - 1;
        }
        array[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 5;
    int *array = generateRandomArray(size);
    printf("Original Array: ");
    printArray(array, size);
    insertionSort(array, size);
    printf("Sorted Array: ");
    printArray(array, size);
    free(array);
    return 0;
}