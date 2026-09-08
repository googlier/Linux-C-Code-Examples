#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int array[SIZE];
    int length;
} Array;

void fillArray(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->length; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void bubbleSort(Array *arr) {
    int temp;
    for (int i = 0; i < arr->length - 1; i++) {
        for (int j = 0; j < arr->length - i - 1; j++) {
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
    arr.length = SIZE;
    fillArray(&arr);
    printf("Original array: ");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    return 0;
}