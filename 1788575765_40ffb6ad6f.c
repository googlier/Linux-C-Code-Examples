#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int* array;
    size_t size;
} DynamicArray;

DynamicArray* create_dynamic_array(size_t initial_size) {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->array = (int*)malloc(initial_size * sizeof(int));
    arr->size = initial_size;
    return arr;
}

void add_element(DynamicArray* arr, int value) {
    if (arr->size == 0) {
        arr->size = 1;
        arr->array = (int*)malloc(sizeof(int));
    } else {
        arr->array = (int*)realloc(arr->array, (arr->size + 1) * sizeof(int));
        arr->size++;
    }
    arr->array[arr->size - 1] = value;
}

void print_array(DynamicArray* arr) {
    for (size_t i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray* arr = create_dynamic_array(0);
    add_element(arr, 10);
    add_element(arr, 20);
    add_element(arr, 30);
    print_array(arr);
    free(arr->array);
    free(arr);
    return 0;
}