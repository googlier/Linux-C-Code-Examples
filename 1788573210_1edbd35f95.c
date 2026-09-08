#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->size = 0;
    return array;
}

void insert(DynamicArray* array, int value) {
    if (array->size >= ARRAY_SIZE) {
        printf("Array is full\n");
        return;
    }
    array->data[array->size++] = value;
}

void printArray(DynamicArray* array) {
    printf("Array: ");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray* array = createDynamicArray();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(array, rand() % 100);
    }
    printArray(array);
    free(array);
    return 0;
}