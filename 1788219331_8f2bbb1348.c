#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

void initialize(DynamicArray *array) {
    array->size = 0;
}

void add(DynamicArray *array, int value) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = value;
    } else {
        printf("Array is full\n");
    }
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
    initialize(&array);

    for (int i = 0; i < 150; i++) {
        add(&array, rand() % 100);
    }

    printArray(&array);

    return 0;
}