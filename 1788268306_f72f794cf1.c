#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} Array;

void initializeArray(Array* arr) {
    arr->data = (int*)malloc(sizeof(int) * ARRAY_SIZE);
    arr->size = ARRAY_SIZE;
}

void fillArrayWithRandomValues(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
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
            if (arr->data[j] > arr->data[j + 1]) {
                swap(&arr->data[j], &arr->data[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(0));
    Array arr;
    initializeArray(&arr);
    fillArrayWithRandomValues(&arr);
    printf("Original array:\n");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array:\n");
    printArray(&arr);
    free(arr.data);
    return 0;
}