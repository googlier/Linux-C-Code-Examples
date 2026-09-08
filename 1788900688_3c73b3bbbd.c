#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node *elements;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* create_dynamic_array(int initial_capacity) {
    DynamicArray *array = (DynamicArray*) malloc(sizeof(DynamicArray));
    array->elements = (Node*) malloc(initial_capacity * sizeof(Node));
    array->size = 0;
    array->capacity = initial_capacity;
    return array;
}

void add_element(DynamicArray *array, int value) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->elements = (Node*) realloc(array->elements, array->capacity * sizeof(Node));
    }
    array->elements[array->size].value = value;
    array->size++;
}

void display_array(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    DynamicArray *array = create_dynamic_array(5);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(array, rand() % 100);
    }

    display_array(array);

    free(array->elements);
    free(array);

    return 0;
}