#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int size;
    int *elements;
} Array;

Array* create_array() {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = ARRAY_SIZE;
    arr->elements = (int*)malloc(arr->size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
    return arr;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void insertion_sort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void sort_array(Array *arr) {
    insertion_sort(arr->elements, arr->size);
}

void free_array(Array *arr) {
    free(arr->elements);
    free(arr);
}

int main() {
    Array *arr = create_array();
    printf("Original array: ");
    print_array(arr);
    sort_array(arr);
    printf("Sorted array: ");
    print_array(arr);
    free_array(arr);
    return 0;
}