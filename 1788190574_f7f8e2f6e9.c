#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* create_dynamic_array(int initial_capacity) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(initial_capacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initial_capacity;
    return arr;
}

void resize(DynamicArray *arr) {
    arr->capacity *= 2;
    arr->data = (int*)realloc(arr->data, arr->capacity * sizeof(int));
}

void add(DynamicArray *arr, int value) {
    if (arr->size == arr->capacity) {
        resize(arr);
    }
    arr->data[arr->size++] = value;
}

void print_array(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy_dynamic_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(0));
    DynamicArray *arr = create_dynamic_array(2);
    for (int i = 0; i < 10; i++) {
        add(arr, rand() % 100);
    }
    print_array(arr);
    destroy_dynamic_array(arr);
    return 0;
}