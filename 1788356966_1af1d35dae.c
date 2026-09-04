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

Array *create_array(int size) {
    Array *array = malloc(sizeof(Array));
    array->elements = malloc(size * sizeof(Element));
    array->size = size;
    for (int i = 0; i < size; i++) {
        array->elements[i].value = rand() % 100;
    }
    return array;
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i].value);
    }
    printf("\n");
}

void free_array(Array *array) {
    free(array->elements);
    free(array);
}

void sort_array(Array *array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->elements[j].value > array->elements[j + 1].value) {
                Element temp = array->elements[j];
                array->elements[j] = array->elements[j + 1];
                array->elements[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array *array = create_array(ARRAY_SIZE);
    printf("Original Array: ");
    print_array(array);
    sort_array(array);
    printf("Sorted Array: ");
    print_array(array);
    free_array(array);
    return 0;
}