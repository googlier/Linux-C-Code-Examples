#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray *arr) {
    arr->size = 0;
    arr->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
}

void addElement(DynamicArray *arr, int element) {
    if (arr->size >= ARRAY_SIZE) {
        arr->data = (int *)realloc(arr->data, arr->size * 2 * sizeof(int));
        ARRAY_SIZE *= 2;
    }
    arr->data[arr->size++] = element;
}

int getElement(DynamicArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        return -1;
    }
    return arr->data[index];
}

void freeDynamicArray(DynamicArray *arr) {
    free(arr->data);
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initDynamicArray(&arr);

    for (int i = 0; i < 150; i++) {
        addElement(&arr, rand() % 100);
    }

    for (int i = 0; i < 50; i++) {
        int element = getElement(&arr, i);
        printf("%d ", element);
    }

    freeDynamicArray(&arr);
    return 0;
}