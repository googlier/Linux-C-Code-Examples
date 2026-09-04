#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void freeDynamicArray(DynamicArray *arr) {
    free(arr->array);
    free(arr);
}

void insertElement(DynamicArray *arr, int element) {
    arr->array[arr->size++] = element;
}

void printArray(DynamicArray *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray *arr = createDynamicArray(5);
    for(int i = 0; i < 5; i++) {
        insertElement(arr, rand() % MAX);
    }
    printArray(arr);
    freeDynamicArray(arr);
    return 0;
}