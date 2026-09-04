#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int size;
    int *data;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->data = (int*)malloc(size * sizeof(int));
    return arr;
}

void fill_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 1000;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy_array(Array *arr) {
    free(arr->data);
    free(arr);
}

void selection_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->data[j] < arr->data[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr->data[min_idx];
        arr->data[min_idx] = arr->data[i];
        arr->data[i] = temp;
    }
}

int main() {
    srand(time(0));
    Array *arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    printf("Original array:\n");
    print_array(arr);
    selection_sort(arr);
    printf("Sorted array:\n");
    print_array(arr);
    destroy_array(arr);
    return 0;
}