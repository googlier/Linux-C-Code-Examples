#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->size = 0;
    return arr;
}

void addElement(DynamicArray* arr, int value) {
    if (arr->size >= SIZE) {
        printf("Array is full\n");
        return;
    }
    arr->data[arr->size++] = value;
}

int getElement(DynamicArray* arr, int index) {
    if (index < 0 || index >= arr->size) {
        printf("Index out of bounds\n");
        return -1;
    }
    return arr->data[index];
}

void destroyDynamicArray(DynamicArray* arr) {
    free(arr);
}

int main() {
    srand(time(0));
    DynamicArray* arr = createDynamicArray();

    for (int i = 0; i < SIZE; i++) {
        int value = rand() % 100;
        addElement(arr, value);
    }

    printf("Elements in the array: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", getElement(arr, i));
    }
    printf("\n");

    destroyDynamicArray(arr);

    return 0;
}