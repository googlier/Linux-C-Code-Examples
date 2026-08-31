#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int* elements;
    int size;
} Array;

Array* createArray(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void populateArray(Array* arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Array* arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->elements[j] > arr->elements[j + 1]) {
                swap(&arr->elements[j], &arr->elements[j + 1]);
            }
        }
    }
}

int main() {
    int size = 20;
    Array* arr = createArray(size);
    populateArray(arr);
    printf("Original Array:\n");
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted Array:\n");
    printArray(arr);
    free(arr->elements);
    free(arr);
    return 0;
}