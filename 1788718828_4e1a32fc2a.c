#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int array[SIZE];
} Array;

void fillArray(Array *arr) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(const Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void bubbleSort(Array *arr) {
    int temp;
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array arr;
    fillArray(&arr);
    printf("Original array:\n");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array:\n");
    printArray(&arr);
    return 0;
}