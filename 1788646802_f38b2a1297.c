#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *elements;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->elements = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void fillArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % MAX_SIZE;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

int findMax(Array *arr) {
    int max = arr->elements[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->elements[i] > max) {
            max = arr->elements[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int size = 10;
    Array arr;
    initArray(&arr, size);
    fillArray(&arr);
    printf("Array: ");
    printArray(&arr);
    int max = findMax(&arr);
    printf("Max element: %d\n", max);
    free(arr.elements);
    return 0;
}