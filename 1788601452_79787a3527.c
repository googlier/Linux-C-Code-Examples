#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

void initArray(Array *arr, int size) {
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
        if (minIndex != i) {
            int temp = arr->array[i];
            arr->array[i] = arr->array[minIndex];
            arr->array[minIndex] = temp;
        }
    }
}

int main() {
    Array arr;
    int size = MAX_SIZE;
    initArray(&arr, size);
    printf("Original array:\n");
    printArray(&arr);
    selectionSort(&arr);
    printf("Sorted array:\n");
    printArray(&arr);
    free(arr.array);
    return 0;
}