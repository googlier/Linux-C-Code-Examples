#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int* data;
    int size;
    int capacity;
} DynamicArray;

void initDynamicArray(DynamicArray* array) {
    array->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    array->size = 0;
    array->capacity = ARRAY_SIZE;
}

void addElement(DynamicArray* array, int value) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->data = (int*)realloc(array->data, array->capacity * sizeof(int));
    }
    array->data[array->size++] = value;
}

void printArray(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray array;
    initDynamicArray(&array);

    for (int i = 0; i < 500; i++) {
        addElement(&array, rand() % 1000);
    }

    printArray(&array);

    free(array.data);
    return 0;
}