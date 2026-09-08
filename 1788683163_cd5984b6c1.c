#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int count;
    int capacity;
} DynamicArray;

void initArray(DynamicArray *arr, int initialCapacity) {
    arr->data = malloc(initialCapacity * sizeof(int));
    arr->count = 0;
    arr->capacity = initialCapacity;
}

void freeArray(DynamicArray *arr) {
    free(arr->data);
}

void addElement(DynamicArray *arr, int value) {
    if (arr->count == arr->capacity) {
        arr->capacity *= 2;
        arr->data = realloc(arr->data, arr->capacity * sizeof(int));
    }
    arr->data[arr->count++] = value;
}

int getElement(DynamicArray *arr, int index) {
    if (index >= arr->count) {
        printf("Index out of bounds\n");
        exit(1);
    }
    return arr->data[index];
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->count; i++) {
        printf("%d ", getElement(arr, i));
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    initArray(&arr, SIZE);

    for (int i = 0; i < SIZE; i++) {
        addElement(&arr, rand() % 100);
    }

    printArray(&arr);

    freeArray(&arr);
    return 0;
}