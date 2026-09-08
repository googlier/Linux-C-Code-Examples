#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} Array;

void initializeArray(Array* arr) {
    arr->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Array* arr, int low, int high) {
    int pivot = arr->data[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr->data[j] < pivot) {
            i++;
            swap(&arr->data[i], &arr->data[j]);
        }
    }
    swap(&arr->data[i + 1], &arr->data[high]);
    return (i + 1);
}

void quickSort(Array* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    Array arr;
    initializeArray(&arr);
    quickSort(&arr, 0, arr.size - 1);
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    free(arr.data);
    return 0;
}