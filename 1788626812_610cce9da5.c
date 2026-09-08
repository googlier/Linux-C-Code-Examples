#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int size;
} Array;

void initialize_array(Array *array) {
    array->elements = (Element *)malloc(ARRAY_SIZE * sizeof(Element));
    array->size = ARRAY_SIZE;
}

void populate_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        array->elements[i].value = rand() % 100;
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i].value);
    }
    printf("\n");
}

void free_array(Array *array) {
    free(array->elements);
}

int main() {
    srand(time(NULL));
    Array array;
    initialize_array(&array);
    populate_array(&array);
    printf("Original array: ");
    print_array(&array);
    free_array(&array);
    return 0;
}