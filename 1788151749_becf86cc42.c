#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *array;
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->array = (int *)malloc(arr->size * sizeof(int));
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

int findMax(Array *arr) {
    int max = arr->array[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->array[i] > max) {
            max = arr->array[i];
        }
    }
    return max;
}

int main() {
    srand(time(0));
    Array arr;
    arr.size = ARRAY_SIZE;
    initializeArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    int max = findMax(&arr);
    printf("Maximum element: %d\n", max);
    free(arr.array);
    return 0;
}