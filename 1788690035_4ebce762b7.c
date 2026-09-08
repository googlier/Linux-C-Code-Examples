#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* arr;
    int size;
} Array;

Array* createArray(int size) {
    Array* array = (Array*)malloc(sizeof(Array));
    array->arr = (int*)malloc(size * sizeof(int));
    array->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array->arr[i] = rand() % 100;
    }
    return array;
}

void printArray(Array* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->arr[i]);
    }
    printf("\n");
}

void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; j++) {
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
        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    int size = 10;
    Array* array = createArray(size);
    printf("Original array: ");
    printArray(array);
    quickSort(array->arr, 0, array->size - 1);
    printf("Sorted array: ");
    printArray(array);
    free(array->arr);
    free(array);
    return 0;
}