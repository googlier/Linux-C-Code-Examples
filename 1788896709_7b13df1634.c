#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *array;
    int size;
} Array;

void initArray(Array *arr) {
    arr->array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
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
        for (int j = 0; j < arr->size - 1 - i; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                swap(&arr->array[j], &arr->array[j + 1]);
            }
        }
    }
}

int main() {
    Array arr;
    initArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    free(arr.array);
    return 0;
}