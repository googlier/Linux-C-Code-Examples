#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray *create_dynamic_array(int initial_size) {
    DynamicArray *array = (DynamicArray *)malloc(sizeof(DynamicArray));
    array->data = (int *)malloc(initial_size * sizeof(int));
    array->size = initial_size;
    return array;
}

void add_to_array(DynamicArray *array, int value) {
    if (array->size == ARRAY_SIZE) {
        array->size *= 2;
        array->data = (int *)realloc(array->data, array->size * sizeof(int));
    }
    array->data[array->size - 1] = value;
}

void print_array(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void free_dynamic_array(DynamicArray *array) {
    free(array->data);
    free(array);
}

int main() {
    srand(time(0));
    DynamicArray *array = create_dynamic_array(5);

    for (int i = 0; i < 20; i++) {
        add_to_array(array, rand() % 100);
    }

    print_array(array);

    free_dynamic_array(array);

    return 0;
}