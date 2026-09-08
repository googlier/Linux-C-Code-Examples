#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
} ArrayWrapper;

void initArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void fillArray(Array *arr, int min, int max) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = min + rand() % (max - min + 1);
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void deleteArray(Array *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
}

ArrayWrapper *createArrayWrapper() {
    ArrayWrapper *wrapper = (ArrayWrapper *)malloc(sizeof(ArrayWrapper));
    wrapper->array = (Array *)malloc(sizeof(Array));
    return wrapper;
}

void deleteArrayWrapper(ArrayWrapper *wrapper) {
    deleteArray(wrapper->array);
    free(wrapper->array);
    free(wrapper);
}

int main() {
    srand(time(NULL));

    ArrayWrapper *wrapper = createArrayWrapper();
    initArray(wrapper->array, ARRAY_SIZE);

    fillArray(wrapper->array, 1, 100);
    printArray(wrapper->array);

    deleteArrayWrapper(wrapper);

    return 0;
}