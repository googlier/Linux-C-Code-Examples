#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *elements;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->size = size;
    arr->elements = (int *)malloc(size * sizeof(int));
    if (arr->elements == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
}

void fillArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr, ARRAY_SIZE);
    fillArray(&arr);
    quickSort(arr.elements, 0, arr.size - 1);
    printf("Sorted array:\n");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.elements[i]);
    }
    printf("\n");
    free(arr.elements);
    return 0;
}