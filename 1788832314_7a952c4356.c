#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *elements;
} Array;

void insertSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

Array* generateArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->elements = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    Array *arr = generateArray(size);
    printf("Original Array: ");
    printArray(arr);
    insertSort(arr->elements, size);
    printf("Sorted Array: ");
    printArray(arr);
    free(arr->elements);
    free(arr);
    return 0;
}