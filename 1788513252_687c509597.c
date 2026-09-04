#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int initial_size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(initial_size * sizeof(int));
    arr->size = initial_size;
    return arr;
}

void resize_dynamic_array(DynamicArray *arr, int new_size) {
    arr->data = (int*)realloc(arr->data, new_size * sizeof(int));
    arr->size = new_size;
}

void add_element(DynamicArray *arr, int element) {
    if (arr->size == 0) {
        resize_dynamic_array(arr, 1);
    } else if (arr->size == arr->data[arr->size - 1]) {
        resize_dynamic_array(arr, arr->size * 2);
    }
    arr->data[arr->size++] = element;
}

void shuffle_array(DynamicArray *arr) {
    srand(time(0));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int find_element(DynamicArray *arr, int element) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == element) {
            return i;
        }
    }
    return -1;
}

void free_dynamic_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    DynamicArray *arr = create_dynamic_array(0);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(arr, i);
    }

    shuffle_array(arr);

    int element_to_find = 42;
    int index = find_element(arr, element_to_find);

    if (index != -1) {
        printf("Element %d found at index %d\n", element_to_find, index);
    } else {
        printf("Element %d not found\n", element_to_find);
    }

    free_dynamic_array(arr);

    return 0;
}