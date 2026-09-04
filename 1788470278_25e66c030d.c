#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int* data;
    int size;
} Array;

Array* createArray(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fillArray(Array* arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

int findMax(Array* arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

void freeArray(Array* arr) {
    free(arr->data);
    free(arr);
}

int main() {
    Array* arr = createArray(SIZE);
    fillArray(arr);
    int max = findMax(arr);
    printf("Maximum element: %d\n", max);
    freeArray(arr);
    return 0;
}