#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void freeDynamicArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void insertElement(DynamicArray *arr, int element) {
    arr->data[arr->size++] = element;
}

int getElement(DynamicArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        printf("Index out of bounds\n");
        return -1;
    }
    return arr->data[index];
}

int main() {
    srand(time(0));
    DynamicArray *arr = createDynamicArray(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertElement(arr, rand() % 100);
    }

    printf("Array elements: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", getElement(arr, i));
    }
    printf("\n");

    freeDynamicArray(arr);
    return 0;
}