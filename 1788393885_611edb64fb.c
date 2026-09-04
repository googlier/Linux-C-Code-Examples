#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *array;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->size = size;
    arr->array = (int *)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % MAX_NUM;
    }
}

void bubbleSort(Array *arr) {
    int i, j, temp;
    for (i = 0; i < arr->size - 1; i++) {
        for (j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initializeArray(&arr, 10);
    printf("Original Array: ");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    free(arr.array);
    return 0;
}