#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *array;
    int length;
} Array;

void initArray(Array *arr, int size) {
    arr->array = (int *)malloc(size * sizeof(int));
    arr->length = size;
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void reverseArray(Array *arr) {
    int temp;
    for (int i = 0; i < arr->length / 2; i++) {
        temp = arr->array[i];
        arr->array[i] = arr->array[arr->length - i - 1];
        arr->array[arr->length - i - 1] = temp;
    }
}

int main() {
    Array arr;
    initArray(&arr, SIZE);
    printf("Original Array: ");
    printArray(&arr);
    reverseArray(&arr);
    printf("Reversed Array: ");
    printArray(&arr);
    free(arr.array);
    return 0;
}