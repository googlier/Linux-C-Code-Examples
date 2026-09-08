#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(initialSize * sizeof(int));
    array->size = initialSize;
    return array;
}

void resizeDynamicArray(DynamicArray *array, int newSize) {
    int *newData = (int*)realloc(array->data, newSize * sizeof(int));
    if (newData) {
        array->data = newData;
        array->size = newSize;
    }
}

void addElement(DynamicArray *array, int element) {
    if (array->size == 0) {
        resizeDynamicArray(array, 1);
    }
    if (array->data[array->size - 1] != element) {
        resizeDynamicArray(array, array->size + 1);
        array->data[array->size - 1] = element;
    }
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray *array = createDynamicArray(0);
    int elements[] = {5, 3, 9, 1, 7, 3, 11};
    int numElements = sizeof(elements) / sizeof(elements[0]);

    for (int i = 0; i < numElements; i++) {
        addElement(array, elements[i]);
    }

    printArray(array);

    free(array->data);
    free(array);

    return 0;
}