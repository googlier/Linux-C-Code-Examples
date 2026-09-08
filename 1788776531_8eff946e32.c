#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(DynamicArray arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void reverseArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size / 2; i++) {
        int temp = arr->data[i];
        arr->data[i] = arr->data[arr->size - i - 1];
        arr->data[arr->size - i - 1] = temp;
    }
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initDynamicArray(&arr, ARRAY_SIZE);
    printf("Original array: ");
    printArray(arr);
    reverseArray(&arr);
    printf("Reversed array: ");
    printArray(arr);
    free(arr.data);
    return 0;
}