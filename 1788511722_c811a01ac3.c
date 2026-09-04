#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} DynamicArray;

DynamicArray* initDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->length = 0;
    return array;
}

void addElement(DynamicArray* array, int value) {
    if (array->length < ARRAY_SIZE) {
        array->data[array->length++] = value;
    }
}

int getElement(DynamicArray* array, int index) {
    if (index >= 0 && index < array->length) {
        return array->data[index];
    }
    return -1;
}

void freeDynamicArray(DynamicArray* array) {
    free(array);
}

int main() {
    srand(time(0));
    DynamicArray* array = initDynamicArray();

    for (int i = 0; i < 100; i++) {
        addElement(array, rand() % 100);
    }

    printf("Element at index 50: %d\n", getElement(array, 50));

    freeDynamicArray(array);

    return 0;
}