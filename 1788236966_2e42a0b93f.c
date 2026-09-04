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

void insert(DynamicArray *array, int index, int value) {
    array->data[index] = value;
}

int removeElement(DynamicArray *array, int index) {
    int value = array->data[index];
    for (int i = index; i < array->size - 1; i++) {
        array->data[i] = array->data[i + 1];
    }
    array->size--;
    return value;
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(array, i, rand() % 100);
    }

    printf("Original array:\n");
    printArray(array);

    int indexToRemove = rand() % ARRAY_SIZE;
    int removedValue = removeElement(array, indexToRemove);

    printf("Array after removing element at index %d (value %d):\n", indexToRemove, removedValue);
    printArray(array);

    destroyDynamicArray(array);
    return 0;
}