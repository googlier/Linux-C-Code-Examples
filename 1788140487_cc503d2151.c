```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int* data;
    int size;
    int capacity;
} Array;

void initArray(Array* arr, int capacity) {
    arr->data = (int*)malloc(capacity * sizeof(int));
    arr->size = 0;
    arr->capacity = capacity;
}

void insertArray(Array* arr, int value) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->data = (int*)realloc(arr->data, arr->capacity * sizeof(int));
    }
    arr->data[arr->size++] = value;
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void freeArray(Array* arr) {
    free(arr->data);
}

int main() {
    Array arr;
    initArray(&arr, 5);

    insertArray(&arr, 10);
    insertArray(&arr, 20);
    insertArray(&arr, 30);
    insertArray(&arr, 40);
    insertArray(&arr, 50);
    insertArray(&arr, 60);

    printArray(&arr);

    freeArray(&arr);

    return 0;
}
```