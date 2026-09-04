#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = SIZE;
    srand(time(NULL));
    for(int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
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

int main() {
    Array arr;
    initializeArray(&arr);
    printf("Original Array: \n");
    printArray(&arr);
    quickSort(arr.data, 0, arr.size - 1);
    printf("Sorted Array: \n");
    printArray(&arr);
    return 0;
}