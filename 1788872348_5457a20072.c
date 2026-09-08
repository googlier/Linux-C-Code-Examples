#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array array;
} ArrayWrapper;

typedef ArrayWrapper* ArrayWrapperPtr;

Array* createArray(int size) {
    Array *array = (Array*)malloc(sizeof(Array));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void deleteArray(Array *array) {
    free(array->data);
    free(array);
}

ArrayWrapper* createArrayWrapper(int size) {
    ArrayWrapper *arrayWrapper = (ArrayWrapper*)malloc(sizeof(ArrayWrapper));
    arrayWrapper->array = *createArray(size);
    return arrayWrapper;
}

void deleteArrayWrapper(ArrayWrapper *arrayWrapper) {
    deleteArray(&arrayWrapper->array);
    free(arrayWrapper);
}

void fillArrayRandomly(Array *array) {
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

int main() {
    srand(time(NULL));

    int size = rand() % 10 + 1;
    ArrayWrapperPtr arrayWrapper = createArrayWrapper(size);
    fillArrayRandomly(&arrayWrapper->array);

    printf("Random Array: ");
    for (int i = 0; i < arrayWrapper->array.size; i++) {
        printf("%d ", arrayWrapper->array.data[i]);
    }
    printf("\n");

    deleteArrayWrapper(arrayWrapper);

    return 0;
}