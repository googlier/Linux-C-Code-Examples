#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void initializeArray(Array *arr) {
    arr->length = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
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
    srand(time(NULL));
    Array arr;
    initializeArray(&arr);
    quickSort(&arr, 0, arr.length - 1);
    for (int i = 0; i < arr.length; i++) {
        printf("%d ", arr.data[i]);
    }
    return 0;
}