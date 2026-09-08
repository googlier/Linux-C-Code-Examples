#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void fillArray(Array *arr, int min, int max) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = min + rand() % (max - min + 1);
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void selectionSort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

int main() {
    Array arr;
    initArray(&arr, MAX_SIZE);
    fillArray(&arr, 1, 1000);
    printf("Original Array: ");
    printArray(&arr);

    selectionSort(arr.data, arr.size);
    printf("Sorted Array: ");
    printArray(&arr);

    free(arr.data);
    return 0;
}