#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int* elements;
} Array;

Array* createArray(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->elements = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void freeArray(Array* arr) {
    free(arr->elements);
    free(arr);
}

void bubbleSort(Array* arr) {
    int temp;
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->elements[j] > arr->elements[j + 1]) {
                temp = arr->elements[j];
                arr->elements[j] = arr->elements[j + 1];
                arr->elements[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array* arr = createArray(10);
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted array: ");
    printArray(arr);
    freeArray(arr);
    return 0;
}