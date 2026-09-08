#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

void initializeArray(DynamicArray *array) {
    array->size = 0;
}

void addElement(DynamicArray *array, int element) {
    if (array->size >= ARRAY_SIZE) {
        printf("Array is full!\n");
        return;
    }
    array->data[array->size++] = element;
}

int getElement(DynamicArray *array, int index) {
    if (index < 0 || index >= array->size) {
        printf("Invalid index!\n");
        return -1;
    }
    return array->data[index];
}

void displayArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray array;
    initializeArray(&array);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&array, rand() % 100);
    }

    printf("Array elements: ");
    displayArray(&array);

    int index = rand() % ARRAY_SIZE;
    int value = getElement(&array, index);
    if (value != -1) {
        printf("Element at index %d: %d\n", index, value);
    }

    return 0;
}