#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void add_element(DynamicArray *array, int element) {
    if (array->size == 0) {
        array->data[0] = element;
        array->size = 1;
    } else {
        array->data = (int*)realloc(array->data, (array->size + 1) * sizeof(int));
        array->data[array->size] = element;
        array->size++;
    }
}

void print_array(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroy_dynamic_array(DynamicArray *array) {
    free(array->data);
    free(array);
}

int main() {
    srand(time(NULL));
    DynamicArray *array = create_dynamic_array(0);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(array, rand() % 100);
    }
    print_array(array);
    destroy_dynamic_array(array);
    return 0;
}