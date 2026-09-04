#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int* data;
    int size;
} DynamicArray;

void initArray(DynamicArray* arr, int size) {
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
}

void printArray(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void freeArray(DynamicArray* arr) {
    free(arr->data);
}

int main() {
    srand(time(0));

    DynamicArray arr;
    int size = 10;
    initArray(&arr, size);

    printf("Original array: ");
    printArray(&arr);

    int* max = arr.data;
    for (int i = 1; i < arr.size; i++) {
        if (*max < arr.data[i]) {
            max = &arr.data[i];
        }
    }

    printf("Max value: %d\n", *max);

    freeArray(&arr);

    return 0;
}