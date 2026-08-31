#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void fillArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % MAX;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int partition(Array *arr, int low, int high) {
    int pivot = arr->data[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr->data[j] < pivot) {
            i++;
            int temp = arr->data[i];
            arr->data[i] = arr->data[j];
            arr->data[j] = temp;
        }
    }
    int temp = arr->data[i + 1];
    arr->data[i + 1] = arr->data[high];
    arr->data[high] = temp;
    return (i + 1);
}

void quickSort(Array *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    Array arr;
    int size = 10;
    initArray(&arr, size);
    fillArray(&arr);
    printf("Original array: ");
    printArray(&arr);
    quickSort(&arr, 0, size - 1);
    printf("Sorted array: ");
    printArray(&arr);
    free(arr.data);
    return 0;
}