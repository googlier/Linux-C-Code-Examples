#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *arr) {
    arr->size = 0;
}

void addElement(DynamicArray *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    }
}

int getElement(DynamicArray *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->data[index];
    }
    return -1;
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initArray(&arr);

    for (int i = 0; i < 10; i++) {
        addElement(&arr, rand() % 100);
    }

    printf("Array elements: ");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", getElement(&arr, i));
    }
    printf("\n");

    return 0;
}