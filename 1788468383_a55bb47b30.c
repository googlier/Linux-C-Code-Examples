#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *arr) {
    arr->size = 0;
}

void addElement(DynamicArray *arr, int element) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = element;
    }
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

    for (int i = 0; i < 20; i++) {
        addElement(&arr, rand() % 100);
    }

    printArray(&arr);

    return 0;
}