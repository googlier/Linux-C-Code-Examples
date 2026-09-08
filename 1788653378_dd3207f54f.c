#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

Array createArray(int size) {
    Array arr;
    arr.data = (int *)malloc(size * sizeof(int));
    arr.size = size;
    return arr;
}

void fillArray(Array *arr, int min, int max) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = min + rand() % (max - min + 1);
    }
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Array arr) {
    for (int i = 0; i < arr.size - 1; i++) {
        for (int j = 0; j < arr.size - i - 1; j++) {
            if (arr.data[j] > arr.data[j + 1]) {
                swap(&arr.data[j], &arr.data[j + 1]);
            }
        }
    }
}

int main() {
    Array arr = createArray(ARRAY_SIZE);
    fillArray(&arr, 1, 100);
    printf("Original Array: ");
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted Array: ");
    printArray(arr);
    free(arr.data);
    return 0;
}