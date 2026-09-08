#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *array;
} Array;

Array createArray(int size) {
    Array arr;
    arr.size = size;
    arr.array = (int *)malloc(size * sizeof(int));
    if (arr.array == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    return arr;
}

void fillArrayRandomly(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

int linearSearch(Array arr, int target) {
    for (int i = 0; i < arr.size; i++) {
        if (arr.array[i] == target) {
            return i;
        }
    }
    return -1;
}

void freeArray(Array arr) {
    free(arr.array);
}

int main() {
    int size = 10;
    Array arr = createArray(size);
    fillArrayRandomly(&arr);

    int target = rand() % 100;
    int index = linearSearch(arr, target);

    if (index != -1) {
        printf("Element %d found at index %d\n", target, index);
    } else {
        printf("Element %d not found in the array\n", target);
    }

    freeArray(arr);

    return 0;
}