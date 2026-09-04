#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array(int size) {
    Array *array = (Array*)malloc(sizeof(Array));
    array->elements = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void fill_array_with_random(Array *array) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->elements[i] = rand() % 100;
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

void destroy_array(Array *array) {
    free(array->elements);
    free(array);
}

void bubble_sort(Array *array) {
    int n = array->size;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (array->elements[j] > array->elements[j + 1]) {
                int temp = array->elements[j];
                array->elements[j] = array->elements[j + 1];
                array->elements[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array *array = create_array(ARRAY_SIZE);
    fill_array_with_random(array);
    printf("Original Array: ");
    print_array(array);
    bubble_sort(array);
    printf("Sorted Array: ");
    print_array(array);
    destroy_array(array);
    return 0;
}