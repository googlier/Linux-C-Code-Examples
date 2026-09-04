#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(initialSize * sizeof(int));
    arr->size = initialSize;
    for (int i = 0; i < initialSize; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void resizeDynamicArray(DynamicArray* arr, int newSize) {
    int* newData = (int*)realloc(arr->data, newSize * sizeof(int));
    if (newData != NULL) {
        arr->data = newData;
        arr->size = newSize;
    }
}

void printDynamicArray(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void insertAt(DynamicArray* arr, int index, int value) {
    if (index < 0 || index > arr->size) {
        return;
    }
    resizeDynamicArray(arr, arr->size + 1);
    for (int i = arr->size - 1; i > index; i--) {
        arr->data[i] = arr->data[i - 1];
    }
    arr->data[index] = value;
}

int main() {
    srand(time(NULL));
    DynamicArray* arr = createDynamicArray(5);
    printDynamicArray(arr);
    insertAt(arr, 2, 99);
    printDynamicArray(arr);
    free(arr->data);
    free(arr);
    return 0;
}