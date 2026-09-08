#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} Array;

void initializeArray(Array* arr, int size) {
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
}

void fillArrayWithRandomNumbers(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array* arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array arr;
    int size = 10;
    initializeArray(&arr, size);
    fillArrayWithRandomNumbers(&arr);
    printf("Original Array: ");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    free(arr.data);
    return 0;
}