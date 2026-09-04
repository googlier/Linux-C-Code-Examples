#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
    int capacity;
} DynamicArray;

void dynamic_array_init(DynamicArray* arr, int initial_capacity) {
    arr->data = (int*)malloc(initial_capacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initial_capacity;
}

void dynamic_array_append(DynamicArray* arr, int value) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->data = (int*)realloc(arr->data, arr->capacity * sizeof(int));
    }
    arr->data[arr->size++] = value;
}

int dynamic_array_get(DynamicArray* arr, int index) {
    if (index < 0 || index >= arr->size) {
        return -1;
    }
    return arr->data[index];
}

void dynamic_array_free(DynamicArray* arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    dynamic_array_init(&arr, 10);

    for (int i = 0; i < ARRAY_SIZE; ++i) {
        dynamic_array_append(&arr, rand() % 100);
    }

    printf("Random number at index 50: %d\n", dynamic_array_get(&arr, 50));

    dynamic_array_free(&arr);
    return 0;
}