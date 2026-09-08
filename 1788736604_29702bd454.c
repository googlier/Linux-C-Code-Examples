#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

typedef struct {
    int *array;
    int length;
} DynamicArray;

void initializeArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

DynamicArray *createDynamicArray() {
    DynamicArray *da = (DynamicArray *)malloc(sizeof(DynamicArray));
    da->array = (int *)malloc(SIZE * sizeof(int));
    da->length = SIZE;
    return da;
}

void deleteDynamicArray(DynamicArray *da) {
    free(da->array);
    free(da);
}

void insertElement(DynamicArray *da, int element) {
    if (da->length == SIZE) {
        da->array = (int *)realloc(da->array, (da->length + 1) * sizeof(int));
        da->length++;
    }
    da->array[da->length - 1] = element;
}

int getElement(DynamicArray *da, int index) {
    if (index < 0 || index >= da->length) {
        return -1;
    }
    return da->array[index];
}

int main() {
    srand(time(0));
    Array arr;
    DynamicArray *da = createDynamicArray();

    initializeArray(&arr);
    printf("Original Array: ");
    printArray(&arr);

    for (int i = 0; i < SIZE; i++) {
        insertElement(da, arr.data[i]);
    }

    printf("Dynamic Array: ");
    for (int i = 0; i < da->length; i++) {
        printf("%d ", getElement(da, i));
    }
    printf("\n");

    deleteDynamicArray(da);
    return 0;
}