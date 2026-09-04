#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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

void destroyDynamicArray(DynamicArray *arr) {
    free(arr->array);
    free(arr);
}

void insert(DynamicArray *arr, int value) {
    arr->array[arr->size - 1] = value;
}

void sort(DynamicArray *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = createDynamicArray(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(arr, rand() % 100);
    }
    printf("Original array: ");
    printArray(arr);
    sort(arr);
    printf("Sorted array: ");
    printArray(arr);
    destroyDynamicArray(arr);
    return 0;
}