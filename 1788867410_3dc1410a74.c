#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *array;
    int capacity;
} DynamicArray;

void initArray(DynamicArray *arr, int capacity) {
    arr->array = (int *)malloc(capacity * sizeof(int));
    arr->capacity = capacity;
}

void insert(DynamicArray *arr, int value) {
    if (arr->capacity == 0) {
        initArray(arr, 1);
    } else if (arr->array[arr->capacity - 1] != 0) {
        arr->array = (int *)realloc(arr->array, 2 * arr->capacity * sizeof(int));
        arr->capacity *= 2;
    }
    arr->array[arr->capacity - 1] = value;
}

int find(DynamicArray *arr, int value) {
    for (int i = 0; i < arr->capacity; i++) {
        if (arr->array[i] == value) {
            return i;
        }
    }
    return -1;
}

void freeArray(DynamicArray *arr) {
    free(arr->array);
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    initArray(&arr, 0);

    for (int i = 0; i < SIZE; i++) {
        insert(&arr, rand() % 100);
    }

    int searchValue = rand() % 100;
    int index = find(&arr, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    freeArray(&arr);
    return 0;
}