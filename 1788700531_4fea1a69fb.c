#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

void fillArray(Array *arr, int min, int max) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % (max - min + 1) + min;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void bubbleSort(Array *arr) {
    int temp;
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array arr;
    arr.size = SIZE;
    arr.array = (int *)malloc(arr.size * sizeof(int));
    fillArray(&arr, 1, 1000);
    printf("Original array:\n");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array:\n");
    printArray(&arr);
    free(arr.array);
    return 0;
}