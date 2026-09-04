#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void insertElement(Array *arr, int value) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = value;
    }
}

int getElement(Array *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->data[index];
    }
    return -1;
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertElement(&arr, rand() % 100);
    }

    printf("Array elements: ");
    printArray(&arr);

    int index = rand() % ARRAY_SIZE;
    int value = getElement(&arr, index);

    if (value != -1) {
        printf("Element at index %d: %d\n", index, value);
    } else {
        printf("Invalid index\n");
    }

    return 0;
}