#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->size = size;
    arr->array = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void insertionSort(int *array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    initializeArray(&arr, ARRAY_SIZE);
    printf("Original array: ");
    printArray(&arr);
    insertionSort(arr.array, arr.size);
    printf("Sorted array: ");
    printArray(&arr);
    free(arr.array);
    return 0;
}