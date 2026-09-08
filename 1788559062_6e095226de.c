#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)calloc(initialSize, sizeof(int));
    arr->size = initialSize;
    return arr;
}

void resizeDynamicArray(DynamicArray *arr, int newSize) {
    arr->data = (int*)realloc(arr->data, newSize * sizeof(int));
    arr->size = newSize;
}

void addElement(DynamicArray *arr, int value) {
    if (arr->size == 0) {
        arr->size = 1;
        arr->data = (int*)malloc(sizeof(int));
    } else if (arr->size == 1) {
        resizeDynamicArray(arr, 2);
    } else {
        resizeDynamicArray(arr, arr->size * 2);
    }
    arr->data[arr->size - 1] = value;
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = createDynamicArray(0);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(arr, rand() % 100);
    }
    printArray(arr);
    free(arr->data);
    free(arr);
    return 0;
}