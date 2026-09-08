#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *elements;
} Array;

Array *createArray(int size) {
    Array *arr = (Array *)malloc(sizeof(Array));
    arr->size = size;
    arr->elements = (int *)malloc(size * sizeof(int));
    return arr;
}

void fillArrayWithRandom(Array *arr) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void freeArray(Array *arr) {
    free(arr->elements);
    free(arr);
}

int main() {
    int size = 10;
    Array *arr = createArray(size);
    fillArrayWithRandom(arr);
    printf("Random Array: ");
    printArray(arr);
    freeArray(arr);
    return 0;
}