#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void fillArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array *arr) {
    int swapped;
    for (int i = 0; i < SIZE - 1; i++) {
        swapped = 0;
        for (int j = 0; j < SIZE - 1 - i; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    fillArray(&arr);
    printf("Original array: ");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    return 0;
}