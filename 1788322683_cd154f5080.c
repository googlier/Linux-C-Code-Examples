#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void init(DynamicArray *arr) {
    arr->size = 0;
}

void add(DynamicArray *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    }
}

void reverse(DynamicArray *arr) {
    for (int i = 0; i < arr->size / 2; i++) {
        int temp = arr->data[i];
        arr->data[i] = arr->data[arr->size - i - 1];
        arr->data[arr->size - i - 1] = temp;
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray arr;
    init(&arr);

    for (int i = 0; i < 10; i++) {
        add(&arr, rand() % 100);
    }

    printf("Original array: ");
    printArray(&arr);

    reverse(&arr);

    printf("Reversed array: ");
    printArray(&arr);

    return 0;
}