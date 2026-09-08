#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int size;
    int array[ARRAY_SIZE];
} DynamicArray;

DynamicArray* create_dynamic_array(int initial_size) {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->size = initial_size;
    for (int i = 0; i < initial_size; i++) {
        arr->array[i] = rand() % 100;
    }
    return arr;
}

void resize_dynamic_array(DynamicArray** arr, int new_size) {
    DynamicArray* new_arr = (DynamicArray*)realloc(*arr, sizeof(DynamicArray));
    new_arr->size = new_size;
    for (int i = (*arr)->size; i < new_size; i++) {
        new_arr->array[i] = rand() % 100;
    }
    *arr = new_arr;
}

int main() {
    srand(time(0));

    DynamicArray* arr = create_dynamic_array(5);
    printf("Original array: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");

    resize_dynamic_array(&arr, 15);
    printf("Resized array: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}