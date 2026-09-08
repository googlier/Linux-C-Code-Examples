#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *array;
    int size;
} Array;

Array* createArray(int size) {
    Array *arr = malloc(sizeof(Array));
    arr->array = malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fillArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                swap(&arr->array[j], &arr->array[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array *arr = createArray(SIZE);
    fillArray(arr);
    printf("Original array: ");
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted array: ");
    printArray(arr);
    free(arr->array);
    free(arr);
    return 0;
}