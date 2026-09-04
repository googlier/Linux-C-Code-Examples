#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray *arr, int initialSize) {
    arr->data = (int *)malloc(initialSize * sizeof(int));
    arr->size = initialSize;
}

void insert(DynamicArray *arr, int value) {
    if (arr->size == 0) {
        initDynamicArray(arr, 1);
    } else if (arr->size == 1) {
        arr->data = (int *)realloc(arr->data, 2 * sizeof(int));
        arr->data[1] = value;
        arr->size = 2;
    } else {
        arr->data = (int *)realloc(arr->data, (arr->size + 1) * sizeof(int));
        arr->data[arr->size] = value;
        arr->size++;
    }
}

void printArray(DynamicArray arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    initDynamicArray(&arr, 0);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(&arr, rand() % 100);
    }

    printArray(arr);

    free(arr.data);

    return 0;
}