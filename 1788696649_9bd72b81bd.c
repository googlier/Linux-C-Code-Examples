#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    size_t size;
} DynamicArray;

DynamicArray* create_dynamic_array(size_t initial_size) {
    DynamicArray *arr = malloc(sizeof(DynamicArray));
    arr->data = malloc(initial_size * sizeof(int));
    arr->size = initial_size;
    return arr;
}

void resize_dynamic_array(DynamicArray *arr, size_t new_size) {
    arr->data = realloc(arr->data, new_size * sizeof(int));
    arr->size = new_size;
}

void add_element(DynamicArray *arr, int value) {
    if (arr->size == 0) {
        resize_dynamic_array(arr, 1);
    }
    if (arr->size > 0 && arr->data[arr->size - 1] < value) {
        resize_dynamic_array(arr, arr->size * 2);
    }
    arr->data[arr->size++] = value;
}

int main() {
    DynamicArray *arr = create_dynamic_array(0);
    add_element(arr, 5);
    add_element(arr, 10);
    add_element(arr, 3);
    add_element(arr, 8);

    for (size_t i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");

    free(arr->data);
    free(arr);

    return 0;
}