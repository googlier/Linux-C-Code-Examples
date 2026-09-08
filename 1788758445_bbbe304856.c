#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

Array* create_array() {
    Array *arr = (Array*) malloc(sizeof(Array));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

Iterator* create_iterator(Array *array) {
    Iterator *iter = (Iterator*) malloc(sizeof(Iterator));
    iter->array = array;
    iter->index = 0;
    return iter;
}

int has_next(Iterator *iter) {
    return iter->index < ARRAY_SIZE;
}

int next(Iterator *iter) {
    if (has_next(iter)) {
        return iter->array->data[iter->index++];
    } else {
        return -1; // End of array
    }
}

void destroy_iterator(Iterator *iter) {
    free(iter);
}

void destroy_array(Array *arr) {
    free(arr);
}

int main() {
    srand(time(NULL));
    Array *arr = create_array();
    Iterator *iter = create_iterator(arr);

    while (has_next(iter)) {
        printf("%d ", next(iter));
    }

    printf("\n");

    destroy_iterator(iter);
    destroy_array(arr);

    return 0;
}