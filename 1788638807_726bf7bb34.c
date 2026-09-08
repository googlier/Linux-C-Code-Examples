#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int length;
} DynamicArray;

void initArray(DynamicArray *array) {
    array->length = 0;
}

void insertArray(DynamicArray *array, int value) {
    if (array->length >= SIZE) {
        printf("Array is full!\n");
        return;
    }
    array->data[array->length++] = value;
}

int searchArray(DynamicArray *array, int value) {
    for (int i = 0; i < array->length; i++) {
        if (array->data[i] == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    DynamicArray array;
    initArray(&array);

    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        insertArray(&array, rand() % 100);
    }

    int value = array.data[rand() % array.length];
    int index = searchArray(&array, value);

    if (index != -1) {
        printf("Value %d found at index %d\n", value, index);
    } else {
        printf("Value %d not found\n", value);
    }

    return 0;
}