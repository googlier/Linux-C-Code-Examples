#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int size;
    int capacity;
} Array;

Array* create_array(int capacity) {
    Array *array = (Array*) malloc(sizeof(Array));
    array->elements = (Element*) malloc(capacity * sizeof(Element));
    array->size = 0;
    array->capacity = capacity;
    return array;
}

void destroy_array(Array *array) {
    free(array->elements);
    free(array);
}

void add_element(Array *array, int value) {
    if (array->size >= array->capacity) {
        array->capacity *= 2;
        array->elements = (Element*) realloc(array->elements, array->capacity * sizeof(Element));
    }
    array->elements[array->size].value = value;
    array->size++;
}

void shuffle_array(Array *array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = array->elements[i];
        array->elements[i] = array->elements[j];
        array->elements[j] = temp;
    }
}

int main() {
    Array *array = create_array(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(array, i + 1);
    }

    printf("Original Array: ");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i].value);
    }
    printf("\n");

    shuffle_array(array);

    printf("Shuffled Array: ");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i].value);
    }
    printf("\n");

    destroy_array(array);
    return 0;
}