#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *array;
    int length;
} Array;

void fillArray(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

Array* createArray(int length) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(length * sizeof(int));
    arr->length = length;
    return arr;
}

void freeArray(Array *arr) {
    free(arr->array);
    free(arr);
}

int main() {
    srand(time(NULL));
    Array *arr = createArray(SIZE);
    fillArray(arr);
    printf("Original array: ");
    printArray(arr);
    freeArray(arr);
    return 0;
}