#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array() {
    DynamicArray *arr = (DynamicArray*) malloc(sizeof(DynamicArray));
    arr->data = (int*) malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
    return arr;
}

void resize_dynamic_array(DynamicArray *arr, int new_size) {
    arr->data = (int*) realloc(arr->data, new_size * sizeof(int));
    arr->size = new_size;
}

void add_element(DynamicArray *arr, int element) {
    if (arr->size == 0) {
        resize_dynamic_array(arr, 1);
    }
    arr->data[arr->size - 1] = element;
    arr->size++;
}

void print_array(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void free_dynamic_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = create_dynamic_array();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(arr, rand() % 100);
    }

    print_array(arr);

    free_dynamic_array(arr);

    return 0;
}