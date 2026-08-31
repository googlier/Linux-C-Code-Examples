#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
}

void fillArrayWithRandomNumbers(Array *arr) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int findMax(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    Array arr;
    initializeArray(&arr);
    fillArrayWithRandomNumbers(&arr);
    printf("Array: ");
    printArray(&arr);
    printf("Max: %d\n", findMax(&arr));
    free(arr.data);
    return 0;
}