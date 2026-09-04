#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

Array createArray(int size) {
    Array arr;
    arr.size = size;
    arr.elements = (int *)malloc(size * sizeof(int));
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
}

int main() {
    srand(time(NULL));
    Array arr = createArray(ARRAY_SIZE);
    fillArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    destroyArray(&arr);
    return 0;
}