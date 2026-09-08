#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void destroyDynamicArray(DynamicArray* arr) {
    free(arr->data);
    free(arr);
}

void fillArrayWithRandom(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 1000;
    }
}

void printArray(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray* arr = createDynamicArray(ARRAY_SIZE);
    fillArrayWithRandom(arr);
    printArray(arr);
    destroyDynamicArray(arr);
    return 0;
}