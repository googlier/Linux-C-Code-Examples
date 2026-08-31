#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

void initializeArray(Array *array) {
    array->elements = (int *)malloc(ARRAY_SIZE * sizeof(int));
    array->size = ARRAY_SIZE;
}

void fillArrayWithRandomNumbers(Array *array) {
    for (int i = 0; i < array->size; i++) {
        array->elements[i] = rand() % 100;
    }
}

void printArray(const Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

void quickSort(int *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int partition(int *arr, int low, int high) {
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
    srand(time(NULL));
    Array array;
    initializeArray(&array);
    fillArrayWithRandomNumbers(&array);
    printf("Original Array: ");
    printArray(&array);
    quickSort(array.elements, 0, array.size - 1);
    printf("Sorted Array: ");
    printArray(&array);
    free(array.elements);
    return 0;
}