#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

void init(DynamicArray *arr) {
    arr->size = 0;
}

void append(DynamicArray *arr, int value) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = value;
    }
}

void swap(DynamicArray *arr, int i, int j) {
    int temp = arr->data[i];
    arr->data[i] = arr->data[j];
    arr->data[j] = temp;
}

int partition(DynamicArray *arr, int low, int high) {
    int pivot = arr->data[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr->data[j] < pivot) {
            i++;
            swap(arr, i, j);
        }
    }
    swap(arr, i + 1, high);
    return (i + 1);
}

void quickSort(DynamicArray *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    init(&arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        append(&arr, rand() % 1000);
    }

    quickSort(&arr, 0, arr.size - 1);

    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }

    return 0;
}