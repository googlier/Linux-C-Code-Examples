#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *arr) {
    arr->data = (int *)malloc(SIZE * sizeof(int));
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
    if(low < high) {
        int pivot = arr[high];
        int i = low - 1;
        for(int j = low; j < high; j++) {
            if(arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i+1];
        arr[i+1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void sortArray(Array *arr) {
    quickSort(arr->data, 0, arr->size - 1);
}

int main() {
    Array arr;
    initArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    sortArray(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    free(arr.data);
    return 0;
}