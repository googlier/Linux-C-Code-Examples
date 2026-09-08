#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node *elements;
    int size;
    int capacity;
} DynamicArray;

DynamicArray *createDynamicArray(int initialCapacity) {
    DynamicArray *array = (DynamicArray *)malloc(sizeof(DynamicArray));
    array->elements = (Node *)malloc(initialCapacity * sizeof(Node));
    array->size = 0;
    array->capacity = initialCapacity;
    return array;
}

void resizeDynamicArray(DynamicArray *array) {
    array->capacity *= 2;
    array->elements = (Node *)realloc(array->elements, array->capacity * sizeof(Node));
}

void addElement(DynamicArray *array, int value) {
    if (array->size == array->capacity) {
        resizeDynamicArray(array);
    }
    array->elements[array->size].value = value;
    array->size++;
}

int getElement(DynamicArray *array, int index) {
    if (index < 0 || index >= array->size) {
        fprintf(stderr, "Index out of bounds\n");
        exit(1);
    }
    return array->elements[index].value;
}

void freeDynamicArray(DynamicArray *array) {
    free(array->elements);
    free(array);
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray(5);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(array, rand() % 100);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Element at index %d: %d\n", i, getElement(array, i));
    }

    freeDynamicArray(array);
    return 0;
}