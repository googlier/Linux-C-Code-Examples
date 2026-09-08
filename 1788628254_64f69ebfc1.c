#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int array[SIZE];
} Array;

void fillArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Array *arr) {
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                swap(&arr->array[j], &arr->array[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(0));
    Array arr;
    fillArray(&arr);
    printf("Original array:\n");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array:\n");
    printArray(&arr);
    return 0;
}