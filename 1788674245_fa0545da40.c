#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* array;
    int size;
} DynamicArray;

DynamicArray* createArray(int size) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->array = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void fillArray(DynamicArray* array) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->array[i] = rand() % 100;
    }
}

int findMax(DynamicArray* array) {
    int max = array->array[0];
    for (int i = 1; i < array->size; i++) {
        if (array->array[i] > max) {
            max = array->array[i];
        }
    }
    return max;
}

void printArray(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->array[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray* array = createArray(ARRAY_SIZE);
    fillArray(array);
    printArray(array);
    int max = findMax(array);
    printf("Max: %d\n", max);
    free(array->array);
    free(array);
    return 0;
}