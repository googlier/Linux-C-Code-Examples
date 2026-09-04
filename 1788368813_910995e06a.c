#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray *createDynamicArray(int initialSize) {
    DynamicArray *arr = (DynamicArray *)malloc(sizeof(DynamicArray));
    arr->data = (int *)malloc(initialSize * sizeof(int));
    arr->size = initialSize;
    return arr;
}

void resizeDynamicArray(DynamicArray *arr, int newSize) {
    arr->data = (int *)realloc(arr->data, newSize * sizeof(int));
    arr->size = newSize;
}

void addElement(DynamicArray *arr, int element) {
    if (arr->size <= 0) {
        resizeDynamicArray(arr, 1);
    }
    arr->data[arr->size - 1] = element;
    arr->size++;
}

void printDynamicArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray *arr = createDynamicArray(10);

    for (int i = 0; i < 20; i++) {
        addElement(arr, rand() % 100);
    }

    printDynamicArray(arr);

    free(arr->data);
    free(arr);

    return 0;
}