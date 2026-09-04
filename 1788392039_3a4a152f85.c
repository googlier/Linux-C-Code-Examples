#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *array) {
    array->size = 0;
}

void addElement(DynamicArray *array, int element) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = element;
    }
}

int getElement(DynamicArray *array, int index) {
    if (index >= 0 && index < array->size) {
        return array->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    DynamicArray array;
    initArray(&array);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&array, rand() % 100);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Element at index %d: %d\n", i, getElement(&array, i));
    }

    return 0;
}