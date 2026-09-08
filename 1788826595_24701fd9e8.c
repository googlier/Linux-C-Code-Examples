#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(initialSize * sizeof(int));
    array->size = initialSize;
    return array;
}

void addElement(DynamicArray* array, int element) {
    if (array->size == ARRAY_SIZE) {
        array->data = (int*)realloc(array->data, array->size * 2 * sizeof(int));
        array->size *= 2;
    }
    array->data[array->size - 1] = element;
}

void printArray(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray* array = createDynamicArray(10);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(array, rand() % 100);
    }

    printArray(array);

    free(array->data);
    free(array);

    return 0;
}