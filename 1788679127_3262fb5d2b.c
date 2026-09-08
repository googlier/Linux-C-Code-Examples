#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *array;
} DynamicArray;

DynamicArray *createArray(int initialSize) {
    DynamicArray *arr = (DynamicArray *)malloc(sizeof(DynamicArray));
    arr->array = (int *)malloc(initialSize * sizeof(int));
    arr->size = initialSize;
    return arr;
}

void addElement(DynamicArray *arr, int element) {
    if (arr->size == 0) {
        arr->array = (int *)realloc(arr->array, sizeof(int));
        arr->size = 1;
    } else {
        arr->array = (int *)realloc(arr->array, (arr->size + 1) * sizeof(int));
        arr->size++;
    }
    arr->array[arr->size - 1] = element;
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createArray(0);
    for (int i = 0; i < 10; i++) {
        addElement(array, rand() % 100);
    }
    printArray(array);
    free(array->array);
    free(array);
    return 0;
}