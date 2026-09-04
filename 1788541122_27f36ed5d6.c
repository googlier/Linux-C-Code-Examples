#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->elements = (int *)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void insertionSort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main() {
    Array arr;
    initArray(&arr, ARRAY_SIZE);
    printf("Original array: ");
    printArray(&arr);
    insertionSort(arr.elements, arr.size);
    printf("Sorted array: ");
    printArray(&arr);
    free(arr.elements);
    return 0;
}