#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *array;
    int length;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *arr = malloc(sizeof(DynamicArray));
    arr->array = malloc(size * sizeof(int));
    arr->length = size;
    return arr;
}

void addElement(DynamicArray *arr, int element) {
    arr->array = realloc(arr->array, (arr->length + 1) * sizeof(int));
    arr->array[arr->length] = element;
    arr->length++;
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = createDynamicArray(SIZE);

    for (int i = 0; i < SIZE; i++) {
        addElement(arr, rand() % 100);
    }

    printArray(arr);

    free(arr->array);
    free(arr);

    return 0;
}