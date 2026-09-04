#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int size;
} Array;

typedef struct {
    Array *array;
    int currentIndex;
} Iterator;

void initArray(Array *arr, int size) {
    arr->elements = (Element *)malloc(size * sizeof(Element));
    arr->size = size;
}

void addElement(Array *arr, int value) {
    if (arr->currentIndex < arr->size) {
        arr->elements[arr->currentIndex].value = value;
        arr->currentIndex++;
    }
}

Iterator *createIterator(Array *arr) {
    Iterator *iter = (Iterator *)malloc(sizeof(Iterator));
    iter->array = arr;
    iter->currentIndex = 0;
    return iter;
}

int hasNext(Iterator *iter) {
    return iter->currentIndex < iter->array->currentIndex;
}

int next(Iterator *iter) {
    if (hasNext(iter)) {
        return iter->array->elements[iter->currentIndex++].value;
    }
    return -1;
}

void freeArray(Array *arr) {
    free(arr->elements);
}

void freeIterator(Iterator *iter) {
    free(iter);
}

int main() {
    Array arr;
    initArray(&arr, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&arr, rand() % 100);
    }

    Iterator *iter = createIterator(&arr);

    printf("Array elements: ");
    while (hasNext(iter)) {
        printf("%d ", next(iter));
    }
    printf("\n");

    freeArray(&arr);
    freeIterator(iter);

    return 0;
}