#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    size_t size;
    size_t capacity;
} DynamicArray;

DynamicArray* createDynamicArray(size_t initial_capacity) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(initial_capacity * sizeof(int));
    array->size = 0;
    array->capacity = initial_capacity;
    return array;
}

void resizeDynamicArray(DynamicArray* array, size_t new_capacity) {
    array->data = (int*)realloc(array->data, new_capacity * sizeof(int));
    array->capacity = new_capacity;
}

void addElement(DynamicArray* array, int element) {
    if (array->size == array->capacity) {
        resizeDynamicArray(array, array->capacity * 2);
    }
    array->data[array->size++] = element;
}

void printArray(DynamicArray* array) {
    for (size_t i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroyDynamicArray(DynamicArray* array) {
    free(array->data);
    free(array);
}

int main() {
    srand(time(NULL));

    DynamicArray* array = createDynamicArray(1);

    for (int i = 0; i < 100; i++) {
        addElement(array, rand() % 100);
    }

    printArray(array);

    destroyDynamicArray(array);

    return 0;
}