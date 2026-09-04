#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

void initializeArray(DynamicArray *arr, int size) {
    arr->array = (int *)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % MAX;
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void sortArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

void freeArray(DynamicArray *arr) {
    free(arr->array);
    arr->array = NULL;
    arr->size = 0;
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    int size = 10;
    initializeArray(&arr, size);
    printf("Original Array: ");
    printArray(&arr);
    sortArray(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    freeArray(&arr);
    return 0;
}