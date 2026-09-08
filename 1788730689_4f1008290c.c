#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low + (high - low) / 2;
        int pivot = arr[pi];
        int i = low - 1, j = high + 1;
        while (1) {
            do {
                i++;
            } while (arr[i] < pivot);
            do {
                j--;
            } while (arr[j] > pivot);
            if (i >= j) break;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
        quickSort(arr, low, j);
        quickSort(arr, j + 1, high);
    }
}

int main() {
    Array arr;
    initArray(&arr, MAX_SIZE);
    printf("Original Array: ");
    printArray(&arr);
    quickSort(arr.data, 0, arr.size - 1);
    printf("Sorted Array: ");
    printArray(&arr);
    free(arr.data);
    return 0;
}