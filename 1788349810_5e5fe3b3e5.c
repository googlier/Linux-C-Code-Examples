#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Element;

typedef struct {
    Element** elements;
    int size;
    int capacity;
} Array;

void initArray(Array* arr, int initialCapacity) {
    arr->elements = (Element**)malloc(initialCapacity * sizeof(Element*));
    arr->size = 0;
    arr->capacity = initialCapacity;
}

void addElement(Array* arr, Element* elem) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->elements = (Element**)realloc(arr->elements, arr->capacity * sizeof(Element*));
    }
    arr->elements[arr->size++] = elem;
}

Element* getElement(Array* arr, int index) {
    if (index < 0 || index >= arr->size) {
        return NULL;
    }
    return arr->elements[index];
}

void destroyArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        free(arr->elements[i]);
    }
    free(arr->elements);
    arr->elements = NULL;
    arr->size = arr->capacity = 0;
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr, 10);

    for (int i = 0; i < 15; i++) {
        Element* elem = (Element*)malloc(sizeof(Element));
        elem->value = rand() % 100;
        addElement(&arr, elem);
    }

    for (int i = 0; i < arr.size; i++) {
        Element* elem = getElement(&arr, i);
        if (elem != NULL) {
            printf("Element at index %d: %d\n", i, elem->value);
        }
    }

    destroyArray(&arr);

    return 0;
}