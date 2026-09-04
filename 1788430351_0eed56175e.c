#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int size;
    int capacity;
} Array;

void array_init(Array *array, int initial_capacity) {
    array->elements = (Element *)malloc(initial_capacity * sizeof(Element));
    array->size = 0;
    array->capacity = initial_capacity;
}

void array_add(Array *array, Element element) {
    if (array->size >= array->capacity) {
        array->capacity *= 2;
        array->elements = (Element *)realloc(array->elements, array->capacity * sizeof(Element));
    }
    array->elements[array->size++] = element;
}

void array_destroy(Array *array) {
    free(array->elements);
}

void sort_array(Array *array) {
    int i, j;
    Element temp;
    for (i = 0; i < array->size - 1; i++) {
        for (j = 0; j < array->size - i - 1; j++) {
            if (array->elements[j].value > array->elements[j + 1].value) {
                temp = array->elements[j];
                array->elements[j] = array->elements[j + 1];
                array->elements[j + 1] = temp;
            }
        }
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i].value);
    }
    printf("\n");
}

int main() {
    Array array;
    array_init(&array, 5);

    array_add(&array, (Element){5});
    array_add(&array, (Element){3});
    array_add(&array, (Element){8});
    array_add(&array, (Element){1});
    array_add(&array, (Element){2});

    printf("Original array: ");
    print_array(&array);

    sort_array(&array);

    printf("Sorted array: ");
    print_array(&array);

    array_destroy(&array);

    return 0;
}