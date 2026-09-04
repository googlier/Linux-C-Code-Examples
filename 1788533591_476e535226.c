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

void addElement(Array *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    }
}

void removeElement(Array *arr, int index) {
    if (index >= 0 && index < arr->size) {
        for (int i = index; i < arr->size - 1; i++) {
            arr->data[i] = arr->data[i + 1];
        }
        arr->size--;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array myArray;
    initArray(&myArray);

    addElement(&myArray, 10);
    addElement(&myArray, 20);
    addElement(&myArray, 30);

    printArray(&myArray);

    removeElement(&myArray, 1);

    printArray(&myArray);

    return 0;
}