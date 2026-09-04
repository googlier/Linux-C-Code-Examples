#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(initialSize * sizeof(int));
    arr->size = initialSize;
    return arr;
}

void resizeDynamicArray(DynamicArray *arr, int newSize) {
    arr->data = (int*)realloc(arr->data, newSize * sizeof(int));
    arr->size = newSize;
}

void insertElement(DynamicArray *arr, int element) {
    if (arr->size <= 0) {
        resizeDynamicArray(arr, 1);
    } else if (arr->size == arr->size * 2 - 1) {
        resizeDynamicArray(arr, arr->size * 2);
    }
    arr->data[arr->size++] = element;
}

void printDynamicArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray *arr = createDynamicArray(0);
    for (int i = 0; i < MAX_NUM; i++) {
        insertElement(arr, rand() % 100);
    }
    printDynamicArray(arr);
    free(arr->data);
    free(arr);
    return 0;
}