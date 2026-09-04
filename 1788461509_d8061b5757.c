#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *elements;
    int size;
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % MAX;
    }
    return arr;
}

Iterator* create_iterator(Array *array) {
    Iterator *iter = (Iterator*)malloc(sizeof(Iterator));
    iter->array = array;
    iter->index = 0;
    return iter;
}

int has_next(Iterator *iter) {
    return iter->index < iter->array->size;
}

int next(Iterator *iter) {
    return iter->array->elements[iter->index++];
}

void free_array(Array *arr) {
    free(arr->elements);
    free(arr);
}

void free_iterator(Iterator *iter) {
    free(iter);
}

int main() {
    srand(time(NULL));
    Array *array = create_array(10);
    Iterator *iter = create_iterator(array);

    while (has_next(iter)) {
        printf("%d ", next(iter));
    }

    free_array(array);
    free_iterator(iter);
    return 0;
}