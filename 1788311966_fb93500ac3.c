#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void fillArrayWithRandomNumbers(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % MAX_SIZE;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void freeArray(Array *arr) {
    free(arr->data);
}

int main() {
    srand(time(NULL));
    Array arr;
    initializeArray(&arr, 10);
    fillArrayWithRandomNumbers(&arr);
    printf("Random Array: ");
    printArray(&arr);
    freeArray(&arr);
    return 0;
}