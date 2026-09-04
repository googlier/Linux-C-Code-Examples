#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int* elements;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->size = initialSize;
    array->elements = (int*)malloc(initialSize * sizeof(int));
    return array;
}

void resizeDynamicArray(DynamicArray* array, int newSize) {
    int* newElements = (int*)realloc(array->elements, newSize * sizeof(int));
    if (newElements != NULL) {
        array->elements = newElements;
        array->size = newSize;
    }
}

void addElement(DynamicArray* array, int element) {
    resizeDynamicArray(array, array->size + 1);
    array->elements[array->size - 1] = element;
}

int getElement(DynamicArray* array, int index) {
    if (index >= 0 && index < array->size) {
        return array->elements[index];
    }
    return -1;
}

void destroyDynamicArray(DynamicArray* array) {
    free(array->elements);
    free(array);
}

int main() {
    srand(time(NULL));
    DynamicArray* dynamicArray = createDynamicArray(5);

    for (int i = 0; i < 10; i++) {
        int randomElement = rand() % 100;
        addElement(dynamicArray, randomElement);
    }

    for (int i = 0; i < dynamicArray->size; i++) {
        printf("%d ", getElement(dynamicArray, i));
    }

    destroyDynamicArray(dynamicArray);
    return 0;
}