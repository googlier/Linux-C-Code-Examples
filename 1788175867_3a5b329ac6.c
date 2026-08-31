#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *elements;
    int size;
} Array;

void initialize_array(Array *arr) {
    arr->elements = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->elements[j] > arr->elements[j + 1]) {
                swap(&arr->elements[j], &arr->elements[j + 1]);
            }
        }
    }
}

int main() {
    Array arr;
    initialize_array(&arr);
    printf("Original array:\n");
    print_array(&arr);
    bubble_sort(&arr);
    printf("Sorted array:\n");
    print_array(&arr);
    free(arr.elements);
    return 0;
}