#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int length;
} Array;

void insertSort(Array *arr) {
    int i, j, key;
    for (i = 1; i < arr->length; i++) {
        key = arr->data[i];
        j = i - 1;
        while (j >= 0 && arr->data[j] > key) {
            arr->data[j + 1] = arr->data[j];
            j = j - 1;
        }
        arr->data[j + 1] = key;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array arr;
    arr.length = SIZE;
    for (int i = 0; i < SIZE; i++) {
        arr.data[i] = rand() % 100;
    }
    printf("Original array: ");
    printArray(&arr);
    insertSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    return 0;
}