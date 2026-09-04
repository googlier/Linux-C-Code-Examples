#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *arr) {
    arr->size = 0;
}

void addElement(DynamicArray *arr, int element) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = element;
    }
}

int getElement(DynamicArray *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->data[index];
    }
    return -1;
}

void removeElement(DynamicArray *arr, int index) {
    if (index >= 0 && index < arr->size) {
        for (int i = index; i < arr->size - 1; i++) {
            arr->data[i] = arr->data[i + 1];
        }
        arr->size--;
    }
}

int main() {
    DynamicArray myArray;
    initArray(&myArray);

    addElement(&myArray, 10);
    addElement(&myArray, 20);
    addElement(&myArray, 30);

    printf("Element at index 1: %d\n", getElement(&myArray, 1));

    removeElement(&myArray, 1);

    printf("Element at index 1 after removal: %d\n", getElement(&myArray, 1));

    return 0;
}