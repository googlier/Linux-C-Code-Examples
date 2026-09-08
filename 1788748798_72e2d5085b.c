#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void fillArray(Array *arr, int min, int max) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % (max - min + 1) + min;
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

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr, 10);
    fillArray(&arr, 1, 100);
    int target = rand() % 100 + 1;
    int index = linearSearch(&arr, target);
    if (index != -1) {
        printf("Element %d found at index %d\n", target, index);
    } else {
        printf("Element %d not found\n", target);
    }
    free(arr.data);
    return 0;
}