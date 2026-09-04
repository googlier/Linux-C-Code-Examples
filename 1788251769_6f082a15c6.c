#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int* data;
    size_t size;
} Array;

void initArray(Array* arr, size_t size) {
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(0));
    for (size_t i = 0; i < size; ++i) {
        arr->data[i] = rand() % 100;
    }
}

void freeArray(Array* arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
}

void printArray(const Array* arr) {
    for (size_t i = 0; i < arr->size; ++i) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int findMax(const Array* arr) {
    int max = arr->data[0];
    for (size_t i = 1; i < arr->size; ++i) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    Array arr;
    initArray(&arr, 10);
    printf("Array: ");
    printArray(&arr);
    int max = findMax(&arr);
    printf("Max: %d\n", max);
    freeArray(&arr);
    return 0;
}