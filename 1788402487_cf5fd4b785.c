#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *arr;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->size = size;
    arr->arr = (int *)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->arr[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->arr[i]);
    }
    printf("\n");
}

void bubbleSort(Array *arr) {
    int temp;
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->arr[j] > arr->arr[j + 1]) {
                temp = arr->arr[j];
                arr->arr[j] = arr->arr[j + 1];
                arr->arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array arr;
    initArray(&arr, 10);
    printf("Original Array: ");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    free(arr.arr);
    return 0;
}