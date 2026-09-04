#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Element;

typedef struct {
    Element* elements;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->elements = (Element*)malloc(sizeof(Element) * ARRAY_SIZE);
    array->size = 0;
    array->capacity = ARRAY_SIZE;
    return array;
}

void addElement(DynamicArray* array, int value) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->elements = (Element*)realloc(array->elements, sizeof(Element) * array->capacity);
    }
    array->elements[array->size].value = value;
    array->size++;
}

int getElement(DynamicArray* array, int index) {
    if (index >= 0 && index < array->size) {
        return array->elements[index].value;
    }
    return -1; // Return -1 for invalid index
}

void freeDynamicArray(DynamicArray* array) {
    free(array->elements);
    free(array);
}

void shuffleArray(DynamicArray* array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = array->elements[i];
        array->elements[i] = array->elements[j];
        array->elements[j] = temp;
    }
}

int main() {
    DynamicArray* array = createDynamicArray();

    for (int i = 0; i < 100; i++) {
        addElement(array, i);
    }

    shuffleArray(array);

    for (int i = 0; i < 100; i++) {
        printf("%d ", getElement(array, i));
    }

    freeDynamicArray(array);

    return 0;
}