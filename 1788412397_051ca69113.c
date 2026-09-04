#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *array;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->size = size;
    arr->array = (int *)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % MAX_NUM;
    }
}

void selectionSort(Array *arr) {
    int min_idx, temp;
    for (int i = 0; i < arr->size - 1; i++) {
        min_idx = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->array[j] < arr->array[min_idx]) {
                min_idx = j;
            }
        }
        temp = arr->array[min_idx];
        arr->array[min_idx] = arr->array[i];
        arr->array[i] = temp;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    int size = 10;
    initializeArray(&arr, size);
    printf("Original array: ");
    printArray(&arr);
    selectionSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    free(arr.array);
    return 0;
}