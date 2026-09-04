#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *array;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->size = size;
    arr->array = (int *)malloc(size * sizeof(int));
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

void selectionSort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->array[j] < arr->array[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr->array[minIndex];
        arr->array[minIndex] = arr->array[i];
        arr->array[i] = temp;
    }
}

int main() {
    Array arr;
    int size = 10;
    initializeArray(&arr, size);
    printf("Original Array: ");
    printArray(&arr);
    selectionSort(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    free(arr.array);
    return 0;
}