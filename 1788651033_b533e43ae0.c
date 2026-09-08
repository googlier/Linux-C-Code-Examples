#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void addElement(DynamicArray *array, int element) {
    if (array->size == 0) {
        array->data = (int*)realloc(array->data, sizeof(int));
        array->size = 1;
    } else {
        array->data = (int*)realloc(array->data, (array->size + 1) * sizeof(int));
        array->size++;
    }
    array->data[array->size - 1] = element;
}

int getElement(DynamicArray *array, int index) {
    if (index < 0 || index >= array->size) {
        fprintf(stderr, "Invalid index\n");
        exit(1);
    }
    return array->data[index];
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", getElement(array, i));
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray(0);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(array, rand() % 100);
    }

    printArray(array);

    destroyDynamicArray(array);

    return 0;
}