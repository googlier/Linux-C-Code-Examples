#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
    int capacity;
} Array;

void initArray(Array* arr, int initialCapacity) {
    arr->data = (int*)malloc(initialCapacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initialCapacity;
}

void freeArray(Array* arr) {
    free(arr->data);
}

void addToArray(Array* arr, int value) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->data = (int*)realloc(arr->data, arr->capacity * sizeof(int));
    }
    arr->data[arr->size++] = value;
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr, 5);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addToArray(&arr, rand() % 100);
    }

    printf("Array elements:\n");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    freeArray(&arr);
    return 0;
}