#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int size;
    int *elements;
} Array;

Array* createArray(int size) {
    Array *arr = malloc(sizeof(Array));
    arr->size = size;
    arr->elements = malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
    return arr;
}

void freeArray(Array *arr) {
    free(arr->elements);
    free(arr);
}

void bubbleSort(Array *arr) {
    int n = arr->size;
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr->elements[j] > arr->elements[j+1]) {
                int temp = arr->elements[j];
                arr->elements[j] = arr->elements[j+1];
                arr->elements[j+1] = temp;
            }
        }
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array *arr = createArray(10);
    printf("Original array:\n");
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted array:\n");
    printArray(arr);
    freeArray(arr);
    return 0;
}