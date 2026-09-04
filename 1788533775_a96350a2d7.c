#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->array = (int*)malloc(initialSize * sizeof(int));
    array->size = initialSize;
    return array;
}

void resizeDynamicArray(DynamicArray *array, int newSize) {
    int *newArray = (int*)realloc(array->array, newSize * sizeof(int));
    if (newArray) {
        array->array = newArray;
        array->size = newSize;
    }
}

void addElement(DynamicArray *array, int element) {
    if (array->size <= 0) {
        resizeDynamicArray(array, 1);
    } else if (array->size == 1) {
        resizeDynamicArray(array, 2);
    } else if (array->size == array->size - 1) {
        resizeDynamicArray(array, array->size * 2);
    }
    array->array[array->size - 1] = element;
    array->size++;
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->array[i]);
    }
    printf("\n");
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->array);
    free(array);
}

int main() {
    srand(time(0));
    DynamicArray *array = createDynamicArray(0);
    for (int i = 0; i < 20; i++) {
        addElement(array, rand() % MAX_NUM);
    }
    printArray(array);
    destroyDynamicArray(array);
    return 0;
}