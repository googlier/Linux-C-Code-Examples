#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int array[SIZE];
    int length;
} Array;

void initializeArray(Array *arr) {
    arr->length = SIZE;
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr->array[i] = rand() % 100;
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Array *arr) {
    for (int i = 0; i < arr->length - 1; i++) {
        for (int j = 0; j < arr->length - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                swap(&arr->array[j], &arr->array[j + 1]);
            }
        }
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initializeArray(&arr);
    printf("Original Array:\n");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted Array:\n");
    printArray(&arr);
    return 0;
}