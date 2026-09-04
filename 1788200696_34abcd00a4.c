#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    int *data;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray *arr = (DynamicArray *)malloc(sizeof(DynamicArray));
    arr->data = (int *)malloc(MAX_LEN * sizeof(int));
    arr->size = 0;
    arr->capacity = MAX_LEN;
    return arr;
}

void addElement(DynamicArray *arr, int element) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->data = (int *)realloc(arr->data, arr->capacity * sizeof(int));
    }
    arr->data[arr->size++] = element;
}

void freeDynamicArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void displayArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray *arr = createDynamicArray();
    for (int i = 0; i < 15; i++) {
        addElement(arr, rand() % 100);
    }
    displayArray(arr);
    freeDynamicArray(arr);
    return 0;
}