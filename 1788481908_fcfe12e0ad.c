#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

void init_array(Array *arr) {
    arr->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void init_iterator(Iterator *iter, Array *arr) {
    iter->array = arr;
    iter->index = 0;
}

int has_next(Iterator *iter) {
    return iter->index < iter->array->size;
}

int next(Iterator *iter) {
    if (has_next(iter)) {
        return iter->array->data[iter->index++];
    }
    return -1;
}

void free_array(Array *arr) {
    free(arr->data);
}

int main() {
    Array arr;
    Iterator iter;
    init_array(&arr);
    init_iterator(&iter, &arr);

    printf("Random array elements:\n");
    while (has_next(&iter)) {
        printf("%d ", next(&iter));
    }
    printf("\n");

    free_array(&arr);
    return 0;
}