#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    int capacity;
    int size;
    int *data;
} DynamicArray;

DynamicArray* create_dynamic_array(int initial_capacity) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(initial_capacity * sizeof(int));
    arr->capacity = initial_capacity;
    arr->size = 0;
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

void delete(DynamicArray *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            for (int j = i; j < arr->size - 1; j++) {
                arr->data[j] = arr->data[j + 1];
            }
            arr->size--;
            break;
        }
    }
}

void print_array(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray *arr = create_dynamic_array(2);
    add(arr, 10);
    add(arr, 20);
    add(arr, 30);
    print_array(arr);
    delete(arr, 20);
    print_array(arr);
    free(arr->data);
    free(arr);
    return 0;
}