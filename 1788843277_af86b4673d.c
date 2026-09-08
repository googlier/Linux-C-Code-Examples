#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

void initArray(DynamicArray *array, int size) {
    array->size = size;
    array->data = (int *)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void freeArray(DynamicArray *array) {
    free(array->data);
}

int main() {
    DynamicArray array;
    initArray(&array, ARRAY_SIZE);
    printArray(&array);
    freeArray(&array);
    return 0;
}