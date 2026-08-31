#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array_random(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

int find_max(Array *arr) {
    int max = arr->array[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->array[i] > max) {
            max = arr->array[i];
        }
    }
    return max;
}

void destroy_array(Array *arr) {
    free(arr->array);
    free(arr);
}

int main() {
    srand(time(NULL));
    Array *arr = create_array(SIZE);
    fill_array_random(arr);
    int max = find_max(arr);
    printf("Max element: %d\n", max);
    destroy_array(arr);
    return 0;
}