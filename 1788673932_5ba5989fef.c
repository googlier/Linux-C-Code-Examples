#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Integer;

typedef struct {
    Integer *data;
    int size;
    int capacity;
} Array;

void array_init(Array *array, int initial_capacity) {
    array->data = (Integer *)malloc(initial_capacity * sizeof(Integer));
    array->size = 0;
    array->capacity = initial_capacity;
}

void array_push(Array *array, int value) {
    if (array->size >= array->capacity) {
        array->capacity *= 2;
        array->data = (Integer *)realloc(array->data, array->capacity * sizeof(Integer));
    }
    array->data[array->size].value = value;
    array->size++;
}

int array_get(Array *array, int index) {
    if (index < 0 || index >= array->size) {
        printf("Index out of bounds\n");
        exit(1);
    }
    return array->data[index].value;
}

void array_free(Array *array) {
    free(array->data);
}

int main() {
    Array array;
    array_init(&array, 5);

    array_push(&array, 10);
    array_push(&array, 20);
    array_push(&array, 30);

    printf("Element at index 1: %d\n", array_get(&array, 1));

    array_free(&array);

    return 0;
}