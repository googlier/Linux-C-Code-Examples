#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    int size;
    int capacity;
} Array;

Array* create_array(int initial_capacity) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(initial_capacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initial_capacity;
    return arr;
}

void resize_array(Array *arr) {
    arr->capacity *= 2;
    arr->data = (int*)realloc(arr->data, arr->capacity * sizeof(int));
}

void append_to_array(Array *arr, int value) {
    if (arr->size == arr->capacity) {
        resize_array(arr);
    }
    arr->data[arr->size++] = value;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy_array(Array *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    Array *arr = create_array(2);
    append_to_array(arr, 10);
    append_to_array(arr, 20);
    append_to_array(arr, 30);
    print_array(arr);
    destroy_array(arr);
    return 0;
}