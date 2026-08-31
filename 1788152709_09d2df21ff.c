#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} DynamicArray;

void initArray(DynamicArray *arr) {
    arr->size = 0;
}

void append(DynamicArray *arr, int value) {
    if (arr->size < MAX) {
        arr->data[arr->size++] = value;
    }
}

int getElement(DynamicArray *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->data[index];
    }
    return -1;
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initArray(&arr);

    for (int i = 0; i < 10; i++) {
        append(&arr, rand() % 100);
    }

    printArray(&arr);

    int index = rand() % 10;
    printf("Element at index %d: %d\n", index, getElement(&arr, index));

    return 0;
}