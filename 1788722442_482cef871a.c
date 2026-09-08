#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void free_dynamic_array(DynamicArray* array) {
    free(array->data);
    free(array);
}

void populate_array(DynamicArray* array) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

void print_array(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray* array = create_dynamic_array(ARRAY_SIZE);
    populate_array(array);
    print_array(array);
    free_dynamic_array(array);
    return 0;
}