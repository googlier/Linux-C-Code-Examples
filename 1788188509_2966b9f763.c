#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

DynamicArray* createArray() {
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

void destroyArray(DynamicArray* array) {
    free(array);
}

int main() {
    srand(time(NULL));

    DynamicArray* array = createArray();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(array, rand() % 100);
    }

    printf("Random elements in array:\n");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", getElement(array, i));
    }
    printf("\n");

    destroyArray(array);

    return 0;
}