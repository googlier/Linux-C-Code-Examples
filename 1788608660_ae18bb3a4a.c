#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int element) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = element;
    } else {
        printf("Array is full\n");
    }
}

int getElement(Array *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->data[index];
    } else {
        printf("Invalid index\n");
        return -1;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initArray(&arr);
    addElement(&arr, 10);
    addElement(&arr, 20);
    addElement(&arr, 30);
    printArray(&arr);
    printf("Element at index 1: %d\n", getElement(&arr, 1));
    return 0;
}