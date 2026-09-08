#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int size;
    int *elements;
} Array;

void initArray(Array *arr, int size) {
    arr->size = size;
    arr->elements = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.elements[i]);
    }
    printf("\n");
}

void selectionSort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->elements[j] < arr->elements[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr->elements[min_idx];
        arr->elements[min_idx] = arr->elements[i];
        arr->elements[i] = temp;
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr, MAX_SIZE);
    printf("Original Array: \n");
    printArray(arr);
    selectionSort(&arr);
    printf("Sorted Array: \n");
    printArray(arr);
    free(arr.elements);
    return 0;
}