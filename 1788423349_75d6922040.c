#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array() {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = 0;
    return arr;
}

void add_element(Array *arr, int value) {
    if (arr->size < ARRAY_SIZE) {
        arr->elements[arr->size++] = value;
    }
}

void shuffle_array(Array *arr) {
    srand(time(0));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->elements[i];
        arr->elements[i] = arr->elements[j];
        arr->elements[j] = temp;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void destroy_array(Array *arr) {
    free(arr->elements);
    free(arr);
}

int main() {
    Array *arr = create_array();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(arr, i + 1);
    }
    shuffle_array(arr);
    print_array(arr);
    destroy_array(arr);
    return 0;
}