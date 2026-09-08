#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void add_element(DynamicArray *arr, int value) {
    arr->array[arr->size++] = value;
}

int get_element(DynamicArray *arr, int index) {
    if (index >= arr->size) {
        return -1; // Index out of bounds
    }
    return arr->array[index];
}

void destroy_dynamic_array(DynamicArray *arr) {
    free(arr->array);
    free(arr);
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = create_dynamic_array(ARRAY_SIZE);
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(arr, rand() % 100);
    }

    int index = rand() % ARRAY_SIZE;
    int value = get_element(arr, index);
    printf("Element at index %d is %d\n", index, value);

    destroy_dynamic_array(arr);
    return 0;
}