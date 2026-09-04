#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* data;
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray* arr, int size) {
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void sortArray(DynamicArray* arr) {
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

int main() {
    DynamicArray arr;
    initDynamicArray(&arr, ARRAY_SIZE);
    printArray(&arr);
    sortArray(&arr);
    printArray(&arr);
    free(arr.data);
    return 0;
}