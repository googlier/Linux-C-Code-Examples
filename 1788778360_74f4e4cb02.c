#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *array;
    int size;
} Array;

typedef struct {
    Array *array;
    int index;
} ArrayIterator;

Array *create_array(int size) {
    Array *arr = (Array *)malloc(sizeof(Array));
    arr->array = (int *)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

ArrayIterator *create_iterator(Array *arr) {
    ArrayIterator *iter = (ArrayIterator *)malloc(sizeof(ArrayIterator));
    iter->array = arr;
    iter->index = 0;
    return iter;
}

int has_next(ArrayIterator *iter) {
    return iter->index < iter->array->size;
}

int next(ArrayIterator *iter) {
    return iter->array->array[iter->index++];
}

void destroy_iterator(ArrayIterator *iter) {
    free(iter);
}

void destroy_array(Array *arr) {
    free(arr->array);
    free(arr);
}

int main() {
    Array *arr = create_array(10);
    fill_array(arr);
    ArrayIterator *iter = create_iterator(arr);
    while (has_next(iter)) {
        printf("%d ", next(iter));
    }
    destroy_iterator(iter);
    destroy_array(arr);
    return 0;
}