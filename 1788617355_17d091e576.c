#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int size;
} Array;

void* createArray() {
    Array* arr = malloc(sizeof(Array));
    arr->size = 0;
    return arr;
}

void destroyArray(void* arr) {
    free(arr);
}

void addElement(void* arr, int value) {
    Array* array = (Array*)arr;
    if (array->size < SIZE) {
        array->data[array->size++] = value;
    }
}

int getElement(void* arr, int index) {
    Array* array = (Array*)arr;
    if (index >= 0 && index < array->size) {
        return array->data[index];
    }
    return -1;
}

int main() {
    void* arr = createArray();
    addElement(arr, 10);
    addElement(arr, 20);
    addElement(arr, 30);

    printf("Element at index 1: %d\n", getElement(arr, 1));

    destroyArray(arr);
    return 0;
}