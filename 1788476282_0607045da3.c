#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void insertionSort(Array *arr) {
    for (int i = 1; i < arr->size; i++) {
        int key = arr->data[i];
        int j = i - 1;
        while (j >= 0 && arr->data[j] > key) {
            arr->data[j + 1] = arr->data[j];
            j = j - 1;
        }
        arr->data[j + 1] = key;
    }
}

int main() {
    Array arr;
    initArray(&arr);
    printf("Original array:\n");
    printArray(&arr);
    insertionSort(&arr);
    printf("Sorted array:\n");
    printArray(&arr);
    return 0;
}