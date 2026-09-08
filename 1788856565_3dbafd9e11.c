#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
    int capacity;
} DynamicArray;

void init(DynamicArray* arr, int initialCapacity) {
    arr->data = (int*)malloc(initialCapacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initialCapacity;
}

void resize(DynamicArray* arr, int newCapacity) {
    int* newData = (int*)realloc(arr->data, newCapacity * sizeof(int));
    if (newData != NULL) {
        arr->data = newData;
        arr->capacity = newCapacity;
    }
}

void append(DynamicArray* arr, int value) {
    if (arr->size == arr->capacity) {
        resize(arr, arr->capacity * 2);
    }
    arr->data[arr->size++] = value;
}

void display(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray arr;
    init(&arr, 5);

    for (int i = 0; i < 10; i++) {
        append(&arr, rand() % 100);
    }

    display(&arr);

    free(arr.data);
    return 0;
}