#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int value) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = value;
    }
}

void printArray(const Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&arr, rand() % 100);
    }

    printf("Original array:\n");
    printArray(&arr);

    int max = arr.data[0];
    for (int i = 1; i < arr.size; i++) {
        if (arr.data[i] > max) {
            max = arr.data[i];
        }
    }

    printf("Maximum element: %d\n", max);

    return 0;
}