#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray(int initialCapacity) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(initialCapacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initialCapacity;
    return arr;
}

void resizeDynamicArray(DynamicArray *arr, int newCapacity) {
    arr->data = (int*)realloc(arr->data, newCapacity * sizeof(int));
    arr->capacity = newCapacity;
}

void addElement(DynamicArray *arr, int value) {
    if (arr->size == arr->capacity) {
        resizeDynamicArray(arr, arr->capacity * 2);
    }
    arr->data[arr->size++] = value;
}

void destroyDynamicArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray(5);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(array, rand() % 100);
    }

    printf("Array elements: ");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    destroyDynamicArray(array);
    return 0;
}