#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} DynamicArray;

void initDynamicArray(DynamicArray *arr) {
    arr->count = 0;
}

void insertElement(DynamicArray *arr, int value) {
    if (arr->count < ARRAY_SIZE) {
        arr->data[arr->count++] = value;
    }
}

int getElement(DynamicArray *arr, int index) {
    if (index >= 0 && index < arr->count) {
        return arr->data[index];
    }
    return -1;
}

void bubbleSort(DynamicArray *arr) {
    int i, j;
    for (i = 0; i < arr->count - 1; i++) {
        for (j = 0; j < arr->count - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initDynamicArray(&arr);

    for (int i = 0; i < 20; i++) {
        insertElement(&arr, rand() % 100);
    }

    printf("Original array:\n");
    for (int i = 0; i < arr.count; i++) {
        printf("%d ", getElement(&arr, i));
    }
    printf("\n");

    bubbleSort(&arr);

    printf("Sorted array:\n");
    for (int i = 0; i < arr.count; i++) {
        printf("%d ", getElement(&arr, i));
    }
    printf("\n");

    return 0;
}