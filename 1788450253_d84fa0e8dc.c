#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    size_t size;
} Array;

typedef struct {
    Array* array;
} ArrayFactory;

Array* create_array(size_t size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void destroy_array(Array* arr) {
    free(arr->data);
    free(arr);
}

ArrayFactory* create_array_factory() {
    ArrayFactory* factory = (ArrayFactory*)malloc(sizeof(ArrayFactory));
    factory->array = create_array(10);
    for (size_t i = 0; i < factory->array->size; ++i) {
        factory->array->data[i] = rand() % 100;
    }
    return factory;
}

void destroy_array_factory(ArrayFactory* factory) {
    destroy_array(factory->array);
    free(factory);
}

void print_array(Array* arr) {
    for (size_t i = 0; i < arr->size; ++i) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    ArrayFactory* factory = create_array_factory();
    print_array(factory->array);
    destroy_array_factory(factory);
    return 0;
}