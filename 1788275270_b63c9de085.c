#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *array) {
    array->size = 0;
}

void addElement(DynamicArray *array, int element) {
    if (array->size < MAX_SIZE) {
        array->data[array->size++] = element;
    }
}

void removeElement(DynamicArray *array, int index) {
    if (index >= 0 && index < array->size) {
        for (int i = index; i < array->size - 1; i++) {
            array->data[i] = array->data[i + 1];
        }
        array->size--;
    }
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    DynamicArray array;
    initArray(&array);

    for (int i = 0; i < 15; i++) {
        addElement(&array, rand() % 100);
    }

    printf("Original array: ");
    printArray(&array);

    removeElement(&array, rand() % array.size);

    printf("Array after removing an element: ");
    printArray(&array);

    return 0;
}