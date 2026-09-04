#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray *arr) {
    arr->size = 0;
}

void addElement(DynamicArray *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    } else {
        printf("Array is full!\n");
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
    initDynamicArray(&arr);

    for (int i = 0; i < 15; i++) {
        addElement(&arr, rand() % 100);
    }

    printArray(&arr);

    return 0;
}