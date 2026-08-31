#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fillArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void destroyArray(Array *arr) {
    free(arr->elements);
    free(arr);
}

void bubbleSort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Array *arr = createArray(SIZE);
    fillArray(arr);

    printf("Original array: ");
    printArray(arr);

    bubbleSort(arr->elements, arr->size);

    printf("Sorted array: ");
    printArray(arr);

    destroyArray(arr);

    return 0;
}