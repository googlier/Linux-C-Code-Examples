#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *array;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->array = (int *)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(0));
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

void bubbleSort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void sortArray(Array *arr) {
    bubbleSort(arr->array, arr->size);
}

int main() {
    Array arr;
    initializeArray(&arr, 10);
    printf("Original array: ");
    printArray(&arr);
    sortArray(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    free(arr.array);
    return 0;
}