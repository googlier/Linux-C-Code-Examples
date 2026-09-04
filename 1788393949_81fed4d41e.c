#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createArray(int size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void destroyArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void populateArray(DynamicArray *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void bubbleSort(DynamicArray *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray *arr = createArray(ARRAY_SIZE);
    populateArray(arr);
    printf("Original Array:\n");
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted Array:\n");
    printArray(arr);
    destroyArray(arr);
    return 0;
}