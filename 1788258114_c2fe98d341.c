#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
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

void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array *arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    bubble_sort(arr->elements, arr->size);
    printf("Sorted array: ");
    print_array(arr);
    destroy_array(arr);
    return 0;
}