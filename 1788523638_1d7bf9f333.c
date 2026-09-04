#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* elements;
    int size;
} Array;

typedef struct {
    Array* array;
    int current_index;
} Iterator;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void populate_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

Iterator* create_iterator(Array* arr) {
    Iterator* iter = (Iterator*)malloc(sizeof(Iterator));
    iter->array = arr;
    iter->current_index = 0;
    return iter;
}

int* iterator_next(Iterator* iter) {
    if (iter->current_index >= iter->array->size) {
        return NULL;
    }
    return &iter->array->elements[iter->current_index++];
}

void free_array(Array* arr) {
    free(arr->elements);
    free(arr);
}

void free_iterator(Iterator* iter) {
    free(iter);
}

int main() {
    srand(time(NULL));
    int size = 10;
    Array* arr = create_array(size);
    populate_array(arr);
    Iterator* iter = create_iterator(arr);

    printf("Array elements:\n");
    int* element;
    while ((element = iterator_next(iter)) != NULL) {
        printf("%d\n", *element);
    }

    free_array(arr);
    free_iterator(iter);

    return 0;
}