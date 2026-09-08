#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int size;
    int *elements;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*) malloc(sizeof(Array));
    arr->size = size;
    arr->elements = (int*) malloc(size * sizeof(int));
    return arr;
}

void populate_array(Array *arr) {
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

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void quicksort(int *arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;

        for (int j = low; j < high; j++) {
            if (arr[j] <= pivot) {
                i++;
                swap(&arr[i], &arr[j]);
            }
        }
        swap(&arr[i + 1], &arr[high]);
        int pi = i + 1;

        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    Array *arr = create_array(ARRAY_SIZE);
    populate_array(arr);
    printf("Original array:\n");
    print_array(arr);

    quicksort(arr->elements, 0, arr->size - 1);
    printf("Sorted array:\n");
    print_array(arr);

    free(arr->elements);
    free(arr);

    return 0;
}