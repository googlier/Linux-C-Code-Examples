#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray *array) {
    array->size = 0;
}

void addElement(DynamicArray *array, int element) {
    if (array->size < MAX_SIZE) {
        array->data[array->size++] = element;
    }
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray array;
    initDynamicArray(&array);

    for (int i = 0; i < 10; i++) {
        addElement(&array, rand() % 100);
    }

    printArray(&array);

    return 0;
}