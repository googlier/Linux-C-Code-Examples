#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void addElement(DynamicArray *array, int element) {
    if (array->size == 0) {
        array->data = (int*)realloc(array->data, 1 * sizeof(int));
        array->size = 1;
    }
    array->data = (int*)realloc(array->data, (array->size + 1) * sizeof(int));
    array->data[array->size - 1] = element;
    array->size++;
}

int getElement(DynamicArray *array, int index) {
    if (index >= 0 && index < array->size) {
        return array->data[index];
    }
    return -1;
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

int main() {
    DynamicArray *array = createDynamicArray(0);
    for (int i = 0; i < 10; i++) {
        addElement(array, i);
    }
    for (int i = 0; i < array->size; i++) {
        printf("%d ", getElement(array, i));
    }
    destroyDynamicArray(array);
    return 0;
}