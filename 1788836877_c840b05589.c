#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createArray(int size) {
    DynamicArray *arr = malloc(sizeof(DynamicArray));
    arr->data = malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void addElement(DynamicArray *arr, int value) {
    arr->data = realloc(arr->data, (arr->size + 1) * sizeof(int));
    arr->data[arr->size++] = value;
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void freeArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = createArray(0);
    for (int i = 0; i < 10; i++) {
        addElement(arr, rand() % 100);
    }
    printArray(arr);
    freeArray(arr);
    return 0;
}