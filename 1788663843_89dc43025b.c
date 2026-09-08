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

int addElement(DynamicArray *array, int value) {
    if (array->size >= MAX_SIZE) return -1;
    array->data[array->size++] = value;
    return 0;
}

int removeElement(DynamicArray *array, int value) {
    for (int i = 0; i < array->size; i++) {
        if (array->data[i] == value) {
            for (int j = i; j < array->size - 1; j++) {
                array->data[j] = array->data[j + 1];
            }
            array->size--;
            return 0;
        }
    }
    return -1;
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray array;
    initArray(&array);

    for (int i = 0; i < 10; i++) {
        int value = rand() % 100;
        addElement(&array, value);
    }

    printf("Initial array: ");
    printArray(&array);

    int valueToRemove = array.data[rand() % array.size];
    removeElement(&array, valueToRemove);

    printf("Array after removing %d: ", valueToRemove);
    printArray(&array);

    return 0;
}