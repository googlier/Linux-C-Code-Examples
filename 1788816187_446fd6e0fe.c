#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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

void selectionSort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->data[j] < arr->data[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int temp = arr->data[i];
            arr->data[i] = arr->data[minIndex];
            arr->data[minIndex] = temp;
        }
    }
}

int main() {
    Array arr;
    initArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    selectionSort(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    return 0;
}