#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->elements = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->elements);
    free(array);
}

void fillArrayWithRandomNumbers(DynamicArray *array) {
    srand(time(NULL));
    for(int i = 0; i < array->size; i++) {
        array->elements[i] = rand() % 100;
    }
}

int findMax(DynamicArray *array) {
    int max = array->elements[0];
    for(int i = 1; i < array->size; i++) {
        if(array->elements[i] > max) {
            max = array->elements[i];
        }
    }
    return max;
}

int main() {
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);
    fillArrayWithRandomNumbers(array);
    int max = findMax(array);
    printf("Max value: %d\n", max);
    destroyDynamicArray(array);
    return 0;
}