#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int length;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->length = 0;
    return arr;
}

void addElement(DynamicArray* arr, int value) {
    if (arr->length >= SIZE) {
        printf("Array is full\n");
        return;
    }
    arr->data[arr->length++] = value;
}

int removeElement(DynamicArray* arr, int index) {
    if (index < 0 || index >= arr->length) {
        printf("Invalid index\n");
        return -1;
    }
    int value = arr->data[index];
    for (int i = index; i < arr->length - 1; i++) {
        arr->data[i] = arr->data[i + 1];
    }
    arr->length--;
    return value;
}

void printArray(DynamicArray* arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray* arr = createDynamicArray();
    for (int i = 0; i < SIZE; i++) {
        addElement(arr, rand() % 100);
    }
    printArray(arr);
    int removedValue = removeElement(arr, rand() % arr->length);
    if (removedValue != -1) {
        printf("Removed value: %d\n", removedValue);
    }
    printArray(arr);
    free(arr);
    return 0;
}