#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int* data;
    int size;
} Array;

void initArray(Array* arr, int size) {
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
}

void fillArray(Array* arr) {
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

void bubbleSort(Array* arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - 1 - i; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    int size = rand() % (MAX_SIZE - 10) + 10;
    initArray(&arr, size);
    fillArray(&arr);
    printf("Original array: ");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    free(arr.data);
    return 0;
}