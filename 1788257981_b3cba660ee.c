#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* elements;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->elements = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroyDynamicArray(DynamicArray* array) {
    free(array->elements);
    free(array);
}

void addElement(DynamicArray* array, int element) {
    if (array->size == 0) {
        array->elements = (int*)realloc(array->elements, sizeof(int) * 1);
        array->size = 1;
    }
    array->elements = (int*)realloc(array->elements, sizeof(int) * (array->size + 1));
    array->elements[array->size - 1] = element;
    array->size++;
}

void sortDynamicArray(DynamicArray* array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->elements[j] > array->elements[j + 1]) {
                int temp = array->elements[j];
                array->elements[j] = array->elements[j + 1];
                array->elements[j + 1] = temp;
            }
        }
    }
}

void printDynamicArray(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray* array = createDynamicArray(0);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int element = rand() % 100;
        addElement(array, element);
    }

    sortDynamicArray(array);
    printDynamicArray(array);

    destroyDynamicArray(array);
    return 0;
}