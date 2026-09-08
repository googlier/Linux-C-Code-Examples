#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray *createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray *)malloc(sizeof(DynamicArray));
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void insertElement(DynamicArray *array, int index, int value) {
    array->data[index] = value;
}

int getElement(DynamicArray *array, int index) {
    return array->data[index];
}

int main() {
    srand(time(0));

    DynamicArray *array = createDynamicArray(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertElement(array, i, rand() % 100);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Element at index %d is %d\n", i, getElement(array, i));
    }

    destroyDynamicArray(array);

    return 0;
}