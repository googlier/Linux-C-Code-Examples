#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void deleteDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void fillArrayWithRandomNumbers(DynamicArray *array) {
    srand(time(0));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

int findMaxNumber(DynamicArray *array) {
    int max = array->data[0];
    for (int i = 1; i < array->size; i++) {
        if (array->data[i] > max) {
            max = array->data[i];
        }
    }
    return max;
}

int main() {
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);
    fillArrayWithRandomNumbers(array);
    int maxNumber = findMaxNumber(array);
    printf("Max number: %d\n", maxNumber);
    deleteDynamicArray(array);
    return 0;
}