#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

void init_array(Array *arr, int *values, int size) {
    arr->length = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = values[i];
    }
}

Iterator* create_iterator(Array *arr) {
    Iterator *it = (Iterator*)malloc(sizeof(Iterator));
    it->array = arr;
    it->index = 0;
    return it;
}

int has_next(Iterator *it) {
    return it->index < it->array->length;
}

int next(Iterator *it) {
    if (it->index < it->array->length) {
        return it->array->data[it->index++];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int values[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        values[i] = rand() % 100;
    }

    Array arr;
    init_array(&arr, values, ARRAY_SIZE);

    Iterator *it = create_iterator(&arr);

    while (has_next(it)) {
        printf("%d ", next(it));
    }

    free(it);
    return 0;
}