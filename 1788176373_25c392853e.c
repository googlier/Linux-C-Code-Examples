#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void freeDynamicArray(DynamicArray* arr) {
    free(arr->data);
    free(arr);
}

void addElement(DynamicArray* arr, int element) {
    arr->data[arr->size++] = element;
}

int getElement(DynamicArray* arr, int index) {
    if (index < 0 || index >= arr->size) {
        printf("Index out of bounds\n");
        return -1;
    }
    return arr->data[index];
}

int main() {
    srand(time(NULL));
    int size = rand() % MAX_SIZE + 1;
    DynamicArray* arr = createDynamicArray(size);

    for (int i = 0; i < arr->size; i++) {
        addElement(arr, rand() % 100);
    }

    for (int i = 0; i < arr->size; i++) {
        printf("Element at index %d: %d\n", i, getElement(arr, i));
    }

    freeDynamicArray(arr);
    return 0;
}