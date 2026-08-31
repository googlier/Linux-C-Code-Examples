#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Element;

typedef struct {
    Element* elements;
    int size;
    int capacity;
} Array;

void initArray(Array* array, int capacity) {
    array->elements = (Element*)malloc(capacity * sizeof(Element));
    array->size = 0;
    array->capacity = capacity;
}

void addElement(Array* array, int value) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->elements = (Element*)realloc(array->elements, array->capacity * sizeof(Element));
    }
    array->elements[array->size].value = value;
    array->size++;
}

void printArray(Array* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Array array;
    initArray(&array, 10);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&array, rand() % 100);
    }

    printArray(&array);

    free(array.elements);

    return 0;
}