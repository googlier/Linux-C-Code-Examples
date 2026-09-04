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
} Array;

void initArray(Array* arr) {
    arr->elements = (Element*)malloc(ARRAY_SIZE * sizeof(Element));
    arr->size = 0;
}

void addElement(Array* arr, int value) {
    if (arr->size < ARRAY_SIZE) {
        arr->elements[arr->size].value = value;
        arr->size++;
    }
}

int findMax(Array* arr) {
    int max = arr->elements[0].value;
    for (int i = 1; i < arr->size; i++) {
        if (arr->elements[i].value > max) {
            max = arr->elements[i].value;
        }
    }
    return max;
}

void freeArray(Array* arr) {
    free(arr->elements);
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&arr, rand() % 1000);
    }

    int max = findMax(&arr);
    printf("Max value in array: %d\n", max);

    freeArray(&arr);
    return 0;
}