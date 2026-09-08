#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

int partition(Array *arr, int low, int high) {
    int pivot = arr->data[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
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
    return i + 1;
}

void quickSort(Array *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    Array arr;
    initArray(&arr, 10);
    quickSort(&arr, 0, arr.size - 1);
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    return 0;
}