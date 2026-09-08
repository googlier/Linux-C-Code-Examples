#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create(int size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void destroy(void* ptr) {
    free(ptr);
}

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int initial_size) {
    DynamicArray* arr = (DynamicArray*)create(sizeof(DynamicArray));
    arr->data = (int*)create(initial_size * sizeof(int));
    arr->size = initial_size;
    return arr;
}

void destroy_dynamic_array(DynamicArray* arr) {
    destroy(arr->data);
    destroy(arr);
}

void resize(DynamicArray* arr, int new_size) {
    arr->data = (int*)realloc(arr->data, new_size * sizeof(int));
    if (arr->data == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        exit(1);
    }
    arr->size = new_size;
}

void append(DynamicArray* arr, int value) {
    if (arr->size == 0) {
        resize(arr, 1);
    } else if (arr->size % 10 == 0) {
        resize(arr, arr->size * 2);
    }
    arr->data[arr->size - 1] = value;
}

int main() {
    srand(time(NULL));
    DynamicArray* arr = create_dynamic_array(0);
    for (int i = 0; i < 100; i++) {
        append(arr, rand() % 100);
    }
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
    destroy_dynamic_array(arr);
    return 0;
}