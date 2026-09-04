#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *arr) {
    arr->size = 0;
}

void addElement(DynamicArray *arr, int value) {
    if (arr->size < SIZE) {
        arr->data[arr->size++] = value;
    }
}

int removeElement(DynamicArray *arr, int index) {
    if (index >= 0 && index < arr->size) {
        int value = arr->data[index];
        for (int i = index; i < arr->size - 1; i++) {
            arr->data[i] = arr->data[i + 1];
        }
        arr->size--;
        return value;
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
    srand(time(NULL));
    DynamicArray arr;
    initArray(&arr);

    for (int i = 0; i < 5; i++) {
        addElement(&arr, rand() % 100);
    }

    printf("Original array: ");
    printArray(&arr);

    int indexToRemove = rand() % arr.size;
    int removedValue = removeElement(&arr, indexToRemove);

    printf("Removed value: %d\n", removedValue);
    printf("Array after removal: ");
    printArray(&arr);

    return 0;
}