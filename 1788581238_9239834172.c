#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} DynamicArray;

void init(DynamicArray* arr, int initialSize) {
    arr->data = (int*)malloc(initialSize * sizeof(int));
    arr->size = initialSize;
}

void add(DynamicArray* arr, int value) {
    arr->data = (int*)realloc(arr->data, (arr->size + 1) * sizeof(int));
    arr->data[arr->size++] = value;
}

int find(DynamicArray* arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            return i;
        }
    }
    return -1;
}

void freeArray(DynamicArray* arr) {
    free(arr->data);
}

int main() {
    srand(time(0));
    DynamicArray arr;
    init(&arr, 5);

    for (int i = 0; i < 10; i++) {
        add(&arr, rand() % 100);
    }

    int target = rand() % 100;
    int index = find(&arr, target);

    if (index != -1) {
        printf("Value %d found at index %d\n", target, index);
    } else {
        printf("Value %d not found in the array\n", target);
    }

    freeArray(&arr);
    return 0;
}