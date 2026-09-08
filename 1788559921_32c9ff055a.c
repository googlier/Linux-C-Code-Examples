#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int size;
    int* elements;
} DynamicArray;

DynamicArray* createArray(int size) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->size = size;
    array->elements = (int*)malloc(size * sizeof(int));
    return array;
}

void resizeArray(DynamicArray* array, int newSize) {
    array->elements = (int*)realloc(array->elements, newSize * sizeof(int));
    array->size = newSize;
}

void addElement(DynamicArray* array, int element) {
    if (array->size == 0) {
        array->size = 1;
        array->elements = (int*)malloc(sizeof(int));
    } else {
        resizeArray(array, array->size + 1);
    }
    array->elements[array->size - 1] = element;
}

int getElement(DynamicArray* array, int index) {
    if (index < 0 || index >= array->size) {
        fprintf(stderr, "Index out of bounds\n");
        exit(EXIT_FAILURE);
    }
    return array->elements[index];
}

void freeArray(DynamicArray* array) {
    free(array->elements);
    free(array);
}

int main() {
    DynamicArray* array = createArray(0);
    addElement(array, 10);
    addElement(array, 20);
    printf("Element at index 0: %d\n", getElement(array, 0));
    printf("Element at index 1: %d\n", getElement(array, 1));
    freeArray(array);
    return 0;
}