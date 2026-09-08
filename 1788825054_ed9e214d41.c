#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} Array;

void initializeArray(Array* arr, int size) {
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(0));
    for (int i = 0; i < size; i++) {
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
    Array arr;
    initializeArray(&arr, ARRAY_SIZE);
    printf("Original Array:\n");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted Array:\n");
    printArray(&arr);
    free(arr.data);
    return 0;
}