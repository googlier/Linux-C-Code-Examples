#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->elements = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void addElement(DynamicArray *array, int value) {
    array->elements[array->size++] = value;
}

void displayArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    DynamicArray *array = createDynamicArray(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int randomValue = rand() % 100;
        addElement(array, randomValue);
    }

    printf("Original Array: ");
    displayArray(array);

    for (int i = 0; i < array->size - 1; i++) {
        for (int j = i + 1; j < array->size; j++) {
            if (array->elements[i] > array->elements[j]) {
                int temp = array->elements[i];
                array->elements[i] = array->elements[j];
                array->elements[j] = temp;
            }
        }
    }

    printf("Sorted Array: ");
    displayArray(array);

    free(array->elements);
    free(array);

    return 0;
}