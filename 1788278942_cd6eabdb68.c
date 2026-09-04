#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void fillArrayRandomly(Array *arr) {
    srand(time(NULL));
    for(int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

int main() {
    Array *arr = createArray(10);
    fillArrayRandomly(arr);
    printf("Original array: ");
    printArray(arr);

    // Sorting the array using Bubble Sort
    for(int i = 0; i < arr->size - 1; i++) {
        for(int j = 0; j < arr->size - i - 1; j++) {
            if(arr->elements[j] > arr->elements[j + 1]) {
                int temp = arr->elements[j];
                arr->elements[j] = arr->elements[j + 1];
                arr->elements[j + 1] = temp;
            }
        }
    }

    printf("Sorted array: ");
    printArray(arr);

    free(arr->elements);
    free(arr);

    return 0;
}