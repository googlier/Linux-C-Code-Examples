#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *array;
    int size;
} Array;

void fillArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % MAX_NUM;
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
    srand(time(0));
    int size = rand() % 10 + 1;
    Array arr;
    arr.array = (int *)malloc(size * sizeof(int));
    arr.size = size;

    fillArray(&arr);
    printf("Original array: ");
    printArray(&arr);

    bubbleSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);

    free(arr.array);
    return 0;
}