#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void fillArray(Array *arr, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % (max - min + 1) + min;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

int main() {
    Array arr;
    arr.size = ARRAY_SIZE;
    fillArray(&arr, 1, 100);
    printf("Original Array:\n");
    printArray(&arr);
    quickSort(arr.data, 0, arr.size - 1);
    printf("Sorted Array:\n");
    printArray(&arr);
    return 0;
}