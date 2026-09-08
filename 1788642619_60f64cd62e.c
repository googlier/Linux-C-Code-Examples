#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

void initialize_array(Array *arr) {
    arr->array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
}

void fill_array_randomly(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

Iterator *create_iterator(Array *arr) {
    Iterator *iter = (Iterator *)malloc(sizeof(Iterator));
    iter->array = arr;
    iter->index = 0;
    return iter;
}

int has_next(Iterator *iter) {
    return iter->index < iter->array->size;
}

int next(Iterator *iter) {
    return iter->array->array[iter->index++];
}

void free_array(Array *arr) {
    free(arr->array);
}

void free_iterator(Iterator *iter) {
    free(iter);
}

int main() {
    srand(time(NULL));
    Array arr;
    initialize_array(&arr);
    fill_array_randomly(&arr);
    Iterator *iter = create_iterator(&arr);

    printf("Array elements: ");
    while (has_next(iter)) {
        printf("%d ", next(iter));
    }
    printf("\n");

    free_array(&arr);
    free_iterator(iter);

    return 0;
}