#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} DynamicArray;

void initializeArray(DynamicArray *arr) {
    arr->size = 0;
}

void insertArray(DynamicArray *arr, int value) {
    if (arr->size < SIZE) {
        arr->data[arr->size++] = value;
    }
}

void displayArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray arr;
    initializeArray(&arr);

    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        insertArray(&arr, rand() % 100);
    }

    displayArray(&arr);

    return 0;
}