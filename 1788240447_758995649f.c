#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    size_t size;
} Array;

void initArray(Array *arr, size_t size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void freeArray(Array *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
}

void fillArray(Array *arr) {
    srand(time(NULL));
    for (size_t i = 0; i < arr->size; ++i) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(const Array *arr) {
    for (size_t i = 0; i < arr->size; ++i) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array *arr) {
    for (size_t i = 0; i < arr->size - 1; ++i) {
        for (size_t j = 0; j < arr->size - i - 1; ++j) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array arr;
    initArray(&arr, 10);
    fillArray(&arr);
    printf("Original array:\n");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array:\n");
    printArray(&arr);
    freeArray(&arr);
    return 0;
}