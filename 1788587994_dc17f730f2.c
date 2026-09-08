#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int array[ARRAY_SIZE];
    int size;
} Array;

void initializeArray(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->array[i] = rand() % 100;
        arr->size++;
    }
}

int* findMax(Array *arr) {
    if (arr->size == 0) {
        return NULL;
    }
    int *max = &arr->array[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->array[i] > *max) {
            max = &arr->array[i];
        }
    }
    return max;
}

int main() {
    Array myArray;
    initializeArray(&myArray);
    int *max = findMax(&myArray);
    if (max != NULL) {
        printf("Maximum value in array: %d\n", *max);
    } else {
        printf("Array is empty\n");
    }
    return 0;
}