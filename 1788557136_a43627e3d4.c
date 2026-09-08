#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *array) {
    array->size = 0;
}

void addElement(DynamicArray *array, int value) {
    if (array->size < MAX_SIZE) {
        array->data[array->size++] = value;
    }
}

int getElement(DynamicArray *array, int index) {
    if (index >= 0 && index < array->size) {
        return array->data[index];
    }
    return -1;
}

void removeElement(DynamicArray *array, int index) {
    if (index >= 0 && index < array->size) {
        for (int i = index; i < array->size - 1; i++) {
            array->data[i] = array->data[i + 1];
        }
        array->size--;
    }
}

int findElement(DynamicArray *array, int value) {
    for (int i = 0; i < array->size; i++) {
        if (array->data[i] == value) {
            return i;
        }
    }
    return -1;
}

void sortArray(DynamicArray *array) {
    qsort(array->data, array->size, sizeof(int), (int (*)(const void *, const void *))strcmp);
}

int main() {
    DynamicArray array;
    initArray(&array);

    for (int i = 0; i < 10; i++) {
        addElement(&array, rand() % 100);
    }

    printf("Original array:\n");
    for (int i = 0; i < array.size; i++) {
        printf("%d ", array.data[i]);
    }
    printf("\n");

    sortArray(&array);

    printf("Sorted array:\n");
    for (int i = 0; i < array.size; i++) {
        printf("%d ", array.data[i]);
    }
    printf("\n");

    return 0;
}