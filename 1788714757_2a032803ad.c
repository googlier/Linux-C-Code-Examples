#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fillArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void freeArray(Array *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(NULL));
    int size = rand() % (MAX_SIZE - 1) + 2;
    Array *arr = createArray(size);
    fillArray(arr);
    printf("Original Array: ");
    printArray(arr);
    printf("Sorted Array: ");
    qsort(arr->data, arr->size, sizeof(int), (int (*)(const void *, const void *))strcmp);
    printArray(arr);
    freeArray(arr);
    return 0;
}