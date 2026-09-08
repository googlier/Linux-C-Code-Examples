#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int* elements;
} DynamicArray;

void initArray(DynamicArray* arr, int initialSize) {
    arr->size = initialSize;
    arr->elements = (int*)malloc(initialSize * sizeof(int));
}

void addElement(DynamicArray* arr, int value) {
    arr->elements = (int*)realloc(arr->elements, (arr->size + 1) * sizeof(int));
    arr->elements[arr->size++] = value;
}

int getElement(DynamicArray* arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->elements[index];
    }
    return -1;
}

void freeArray(DynamicArray* arr) {
    free(arr->elements);
}

int main() {
    srand(time(NULL));

    DynamicArray arr;
    initArray(&arr, 2);

    addElement(&arr, 10);
    addElement(&arr, 20);

    printf("Element at index 0: %d\n", getElement(&arr, 0));
    printf("Element at index 1: %d\n", getElement(&arr, 1));

    freeArray(&arr);

    return 0;
}