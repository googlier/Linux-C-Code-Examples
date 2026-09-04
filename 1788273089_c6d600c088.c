#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int array[SIZE];
    int length;
} Array;

Array* createArray() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->length = SIZE;
    for (int i = 0; i < SIZE; i++) {
        arr->array[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Array* arr) {
    for (int i = 0; i < arr->length - 1; i++) {
        for (int j = 0; j < arr->length - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                swap(&arr->array[j], &arr->array[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array* arr = createArray();
    printf("Original array: ");
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted array: ");
    printArray(arr);
    free(arr);
    return 0;
}