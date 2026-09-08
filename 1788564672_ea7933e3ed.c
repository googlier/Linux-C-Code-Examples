#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray *arr = (DynamicArray*) malloc(sizeof(DynamicArray));
    arr->data = (int*) malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void delete_dynamic_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void add_element(DynamicArray *arr, int element) {
    arr->data = (int*) realloc(arr->data, (arr->size + 1) * sizeof(int));
    arr->data[arr->size++] = element;
}

int main() {
    srand(time(0));
    DynamicArray *array = create_dynamic_array(ARRAY_SIZE);

    for(int i = 0; i < ARRAY_SIZE; i++) {
        add_element(array, rand() % 100);
    }

    delete_dynamic_array(array);

    return 0;
}