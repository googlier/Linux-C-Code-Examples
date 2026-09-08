#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

void initialize_array(Array *arr, int size) {
    arr->array = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void fill_random(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - 1 - i; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                swap(&arr->array[j], &arr->array[j + 1]);
            }
        }
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    int size = 10;

    initialize_array(&arr, size);
    fill_random(&arr);
    printf("Original array: ");
    print_array(&arr);

    bubble_sort(&arr);
    printf("Sorted array: ");
    print_array(&arr);

    free(arr.array);
    return 0;
}