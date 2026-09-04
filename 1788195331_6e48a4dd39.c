#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void insertArray(Array *arr, int value) {
    if (arr->size < SIZE) {
        arr->data[arr->size++] = value;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < SIZE; i++) {
        insertArray(&arr, rand() % 100);
    }

    printf("Original array: ");
    printArray(&arr);

    int max = arr.data[0];
    for (int i = 1; i < arr.size; i++) {
        if (arr.data[i] > max) {
            max = arr.data[i];
        }
    }

    printf("Maximum value: %d\n", max);

    return 0;
}