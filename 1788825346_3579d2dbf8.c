#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray *arr = (DynamicArray*) malloc(sizeof(DynamicArray));
    arr->data = (int*) malloc(initialSize * sizeof(int));
    arr->size = initialSize;
    return arr;
}

void addElement(DynamicArray *arr, int element) {
    arr->data = (int*) realloc(arr->data, (arr->size + 1) * sizeof(int));
    arr->data[arr->size] = element;
    arr->size++;
}

int getElement(DynamicArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        return -1; // Invalid index
    }
    return arr->data[index];
}

void freeDynamicArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = createDynamicArray(2);
    addElement(arr, 10);
    addElement(arr, 20);
    printf("Element at index 1: %d\n", getElement(arr, 1));
    freeDynamicArray(arr);
    return 0;
}