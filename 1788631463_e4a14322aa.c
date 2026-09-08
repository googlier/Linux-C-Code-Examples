#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->size = 0;
    return array;
}

void addElement(DynamicArray* array, int element) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = element;
    }
}

int getElement(DynamicArray* array, int index) {
    if (index >= 0 && index < array->size) {
        return array->data[index];
    }
    return -1;
}

void destroyDynamicArray(DynamicArray* array) {
    free(array);
}

int main() {
    srand(time(0));
    DynamicArray* array = createDynamicArray();
    for (int i = 0; i < 15; i++) {
        addElement(array, rand() % 100);
    }
    for (int i = 0; i < array->size; i++) {
        printf("%d ", getElement(array, i));
    }
    printf("\n");
    destroyDynamicArray(array);
    return 0;
}