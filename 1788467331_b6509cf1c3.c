#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *elements;
    int size;
} DynamicArray;

DynamicArray *createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray *)malloc(sizeof(DynamicArray));
    array->elements = (int *)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->elements);
    free(array);
}

void fillArrayWithRandomNumbers(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        array->elements[i] = rand() % 1000;
    }
}

int findMaxNumber(DynamicArray *array) {
    int max = array->elements[0];
    for (int i = 1; i < array->size; i++) {
        if (array->elements[i] > max) {
            max = array->elements[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);
    fillArrayWithRandomNumbers(array);
    int maxNumber = findMaxNumber(array);
    printf("Max number: %d\n", maxNumber);
    destroyDynamicArray(array);
    return 0;
}