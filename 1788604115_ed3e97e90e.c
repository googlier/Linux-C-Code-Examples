#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *array;
} Array;

Array *createArray(int size) {
    Array *arr = (Array *)malloc(sizeof(Array));
    arr->size = size;
    arr->array = (int *)malloc(size * sizeof(int));
    return arr;
}

void fillArrayWithRandom(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void deleteArray(Array *arr) {
    free(arr->array);
    free(arr);
}

int main() {
    srand(time(0));
    Array *arr = createArray(10);
    fillArrayWithRandom(arr);
    printArray(arr);
    deleteArray(arr);
    return 0;
}