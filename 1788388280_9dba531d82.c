#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* createArray(int size) {
    DynamicArray *arr = (DynamicArray*) malloc(sizeof(DynamicArray));
    arr->array = (int*) malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void addElement(DynamicArray *arr, int value) {
    arr->array[arr->size++] = value;
}

void printArray(DynamicArray *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray *arr = createArray(MAX_SIZE);
    for(int i = 0; i < MAX_SIZE; i++) {
        addElement(arr, rand() % 100);
    }
    printArray(arr);
    free(arr->array);
    free(arr);
    return 0;
}