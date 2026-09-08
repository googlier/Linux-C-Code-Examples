#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void freeDynamicArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void fillArrayWithRandom(DynamicArray *arr) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int findMax(DynamicArray *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);
    fillArrayWithRandom(array);
    printf("Random Array: ");
    printArray(array);
    int max = findMax(array);
    printf("Max Value: %d\n", max);
    freeDynamicArray(array);
    return 0;
}