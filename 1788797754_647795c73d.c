#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int* elements;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->elements = (int*)malloc(size * sizeof(int));
    return arr;
}

void fill_array_with_random(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void free_array(Array* arr) {
    free(arr->elements);
    free(arr);
}

void bubble_sort(Array* arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - 1 - i; j++) {
            if (arr->elements[j] > arr->elements[j + 1]) {
                int temp = arr->elements[j];
                arr->elements[j] = arr->elements[j + 1];
                arr->elements[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int size = 10;
    Array* arr = create_array(size);
    fill_array_with_random(arr);
    printf("Original array: ");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    free_array(arr);
    return 0;
}