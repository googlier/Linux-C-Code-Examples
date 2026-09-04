#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->size = size;
    arr->data = (int *)malloc(size * sizeof(int));
    if (arr->data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
}

void fillArrayRandomly(Array *arr) {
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

int main() {
    srand(time(0));
    Array arr;
    initializeArray(&arr, ARRAY_SIZE);
    fillArrayRandomly(&arr);

    int target = rand() % 100;
    int index = linearSearch(&arr, target);

    if (index != -1) {
        printf("Target %d found at index %d\n", target, index);
    } else {
        printf("Target %d not found\n", target);
    }

    free(arr.data);
    return 0;
}