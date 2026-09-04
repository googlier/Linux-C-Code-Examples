#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int array[MAX];
    int size;
} DynamicArray;

void initArray(DynamicArray *arr) {
    arr->size = 0;
}

void addElement(DynamicArray *arr, int element) {
    if (arr->size < MAX) {
        arr->array[arr->size++] = element;
    }
}

int getElement(DynamicArray *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->array[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    initArray(&arr);

    for (int i = 0; i < 10; i++) {
        addElement(&arr, rand() % 100);
    }

    printf("Array elements: ");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", getElement(&arr, i));
    }
    printf("\n");

    return 0;
}