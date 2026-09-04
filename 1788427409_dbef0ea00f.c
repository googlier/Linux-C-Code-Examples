#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Element;

typedef struct {
    Element* elements;
    int size;
    int capacity;
} Vector;

void initVector(Vector* vector, int capacity) {
    vector->elements = (Element*)malloc(capacity * sizeof(Element));
    vector->size = 0;
    vector->capacity = capacity;
}

void pushBack(Vector* vector, Element element) {
    if (vector->size == vector->capacity) {
        vector->capacity *= 2;
        vector->elements = (Element*)realloc(vector->elements, vector->capacity * sizeof(Element));
    }
    vector->elements[vector->size++] = element;
}

void printVector(Vector* vector) {
    for (int i = 0; i < vector->size; i++) {
        printf("%d ", vector->elements[i].value);
    }
    printf("\n");
}

int main() {
    Vector vector;
    initVector(&vector, 5);

    Element elements[10] = {{1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}};
    for (int i = 0; i < 10; i++) {
        pushBack(&vector, elements[i]);
    }

    printVector(&vector);

    free(vector.elements);
    return 0;
}