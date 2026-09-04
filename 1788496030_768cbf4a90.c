#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*) malloc(sizeof(Array));
    arr->elements = (int*) malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void destroy_array(Array *arr) {
    free(arr->elements);
    free(arr);
}

void insertion_sort(int *arr, int size) {
    for(int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));
    Array *arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    insertion_sort(arr->elements, arr->size);
    printf("Sorted array: ");
    print_array(arr);
    destroy_array(arr);
    return 0;
}