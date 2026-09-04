#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray *arr) {
    arr->data = malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
}

void freeDynamicArray(DynamicArray *arr) {
    free(arr->data);
}

void fillArrayWithRandomValues(DynamicArray *arr) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubbleSort(DynamicArray *arr) {
    int temp;
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    DynamicArray arr;
    initDynamicArray(&arr);
    fillArrayWithRandomValues(&arr);
    printf("Original array: ");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    freeDynamicArray(&arr);
    return 0;
}