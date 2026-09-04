#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *elements;
    int size;
    int capacity;
} Array;

void initArray(Array *arr, int initialCapacity) {
    arr->elements = (int *)malloc(initialCapacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initialCapacity;
}

void addElement(Array *arr, int element) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->elements = (int *)realloc(arr->elements, arr->capacity * sizeof(int));
    }
    arr->elements[arr->size++] = element;
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr, 5);

    for (int i = 0; i < 10; i++) {
        addElement(&arr, rand() % 100);
    }

    printArray(&arr);

    free(arr.elements);
    return 0;
}