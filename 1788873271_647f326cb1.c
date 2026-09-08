#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int size;
    int *elements;
} Array;

typedef struct {
    Array array;
    int min;
    int max;
} MinMaxArray;

void initializeArray(Array *array, int size) {
    array->size = size;
    array->elements = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array->elements[i] = rand() % 100;
    }
}

void findMinMax(MinMaxArray *minMaxArray) {
    minMaxArray->min = minMaxArray->array.elements[0];
    minMaxArray->max = minMaxArray->array.elements[0];
    for (int i = 1; i < minMaxArray->array.size; i++) {
        if (minMaxArray->array.elements[i] < minMaxArray->min) {
            minMaxArray->min = minMaxArray->array.elements[i];
        }
        if (minMaxArray->array.elements[i] > minMaxArray->max) {
            minMaxArray->max = minMaxArray->array.elements[i];
        }
    }
}

void freeArray(Array *array) {
    free(array->elements);
}

int main() {
    srand(time(NULL));
    Array array;
    MinMaxArray minMaxArray;
    int size = rand() % (MAX_SIZE - 1) + 1;
    initializeArray(&array, size);
    minMaxArray.array = array;
    findMinMax(&minMaxArray);
    printf("Min: %d, Max: %d\n", minMaxArray.min, minMaxArray.max);
    freeArray(&array);
    return 0;
}