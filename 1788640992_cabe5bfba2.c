#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node *elements;
    int size;
    int capacity;
} DynamicArray;

void initDynamicArray(DynamicArray *array) {
    array->elements = (Node *)malloc(SIZE * sizeof(Node));
    array->size = 0;
    array->capacity = SIZE;
}

void addElement(DynamicArray *array, int value) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->elements = (Node *)realloc(array->elements, array->capacity * sizeof(Node));
    }
    array->elements[array->size].value = value;
    array->size++;
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray array;
    initDynamicArray(&array);

    for (int i = 0; i < 15; i++) {
        addElement(&array, rand() % 100);
    }

    printArray(&array);

    free(array.elements);
    return 0;
}