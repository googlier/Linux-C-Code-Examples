#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int length;
} DynamicArray;

DynamicArray* create_array(int initial_size) {
    DynamicArray *array = (DynamicArray*) malloc(sizeof(DynamicArray));
    array->data = (int*) malloc(initial_size * sizeof(int));
    array->length = initial_size;
    return array;
}

void resize_array(DynamicArray *array, int new_size) {
    array->data = (int*) realloc(array->data, new_size * sizeof(int));
    array->length = new_size;
}

void add_element(DynamicArray *array, int element) {
    if (array->length == 0) {
        resize_array(array, 1);
    } else if (array->length == 1) {
        resize_array(array, 2);
    } else {
        resize_array(array, array->length * 2);
    }
    array->data[array->length - 1] = element;
}

void print_array(DynamicArray *array) {
    for (int i = 0; i < array->length; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray *array = create_array(0);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(array, rand() % 100);
    }
    print_array(array);
    free(array->data);
    free(array);
    return 0;
}