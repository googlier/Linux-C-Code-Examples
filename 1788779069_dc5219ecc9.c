#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

void initArray(DynamicArray *arr, int size) {
    arr->array = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void addElement(DynamicArray *arr, int element) {
    arr->array = (int *)realloc(arr->array, (arr->size + 1) * sizeof(int));
    arr->array[arr->size++] = element;
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray arr;
    initArray(&arr, 5);

    for (int i = 0; i < 5; i++) {
        addElement(&arr, rand() % 100);
    }

    printf("Original Array: ");
    printArray(&arr);

    int searchValue = rand() % 100;
    int found = 0;

    for (int i = 0; i < arr.size; i++) {
        if (arr.array[i] == searchValue) {
            found = 1;
            break;
        }
    }

    if (found) {
        printf("Value %d found in the array\n", searchValue);
    } else {
        printf("Value %d not found in the array\n", searchValue);
    }

    free(arr.array);
    return 0;
}