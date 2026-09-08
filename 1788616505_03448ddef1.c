#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 100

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

void freeDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void addElement(DynamicArray *array, int value) {
    array->data[array->size++] = value;
}

int getElement(DynamicArray *array, int index) {
    if (index < 0 || index >= array->size) {
        return -1;
    }
    return array->data[index];
}

int main() {
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(array, rand() % 100);
    }

    int searchValue = rand() % 100;
    int foundIndex = -1;
    for (int i = 0; i < array->size; i++) {
        if (getElement(array, i) == searchValue) {
            foundIndex = i;
            break;
        }
    }

    printf("Search Value: %d\n", searchValue);
    if (foundIndex != -1) {
        printf("Found at index: %d\n", foundIndex);
    } else {
        printf("Not found\n");
    }

    freeDynamicArray(array);
    return 0;
}