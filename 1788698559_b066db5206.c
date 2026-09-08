#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = malloc(sizeof(Array));
    arr->data = malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void destroy_array(Array *arr) {
    free(arr->data);
    free(arr);
}

void add_element(Array *arr, int element) {
    arr->data[arr->size++] = element;
}

int get_element(Array *arr, int index) {
    if (index >= arr->size) {
        printf("Index out of bounds\n");
        return -1;
    }
    return arr->data[index];
}

int main() {
    Array *arr = create_array(MAX_SIZE);
    add_element(arr, 10);
    add_element(arr, 20);
    add_element(arr, 30);

    printf("Element at index 1: %d\n", get_element(arr, 1));

    destroy_array(arr);
    return 0;
}