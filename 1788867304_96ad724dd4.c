#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray *arr) {
    arr->size = 0;
}

void addElement(DynamicArray *arr, int value) {
    if (arr->size < MAX_NUM) {
        arr->data[arr->size++] = value;
    } else {
        printf("Array is full!\n");
    }
}

int getElement(DynamicArray *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->data[index];
    } else {
        printf("Index out of bounds!\n");
        return -1;
    }
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initDynamicArray(&arr);

    for (int i = 0; i < 15; i++) {
        addElement(&arr, rand() % 100);
    }

    for (int i = 0; i < arr.size; i++) {
        printf("%d ", getElement(&arr, i));
    }

    return 0;
}