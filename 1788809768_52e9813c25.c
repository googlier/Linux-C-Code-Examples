#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fillArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

int linearSearch(Array *arr, int target) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

void freeArray(Array *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(0));
    Array *arr = createArray(ARRAY_SIZE);
    fillArray(arr);
    int target = rand() % 100;
    int result = linearSearch(arr, target);
    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }
    freeArray(arr);
    return 0;
}