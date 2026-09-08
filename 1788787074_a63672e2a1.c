#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int element) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = element;
    }
}

int getElement(Array *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->data[index];
    }
    return -1;
}

int main() {
    Array arr;
    initializeArray(&arr);
    addElement(&arr, 10);
    addElement(&arr, 20);
    addElement(&arr, 30);

    printf("Element at index 1: %d\n", getElement(&arr, 1));

    return 0;
}