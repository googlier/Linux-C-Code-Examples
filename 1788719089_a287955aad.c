#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void populateArray(Array *arr) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int partition(Array *arr, int low, int high) {
    int pivot = arr->data[high];
    int i = (low - 1);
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
    Array arr;
    populateArray(&arr);
    printf("Original Array:\n");
    printArray(&arr);
    quickSort(&arr, 0, SIZE - 1);
    printf("Sorted Array:\n");
    printArray(&arr);
    return 0;
}