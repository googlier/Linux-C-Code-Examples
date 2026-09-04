#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void selection_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->array[j] < arr->array[min_idx]) {
                min_idx = j;
            }
        }
        swap(&arr->array[min_idx], &arr->array[i]);
    }
}

int main() {
    srand(time(0));
    Array *arr = create_array(SIZE);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    selection_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    free(arr->array);
    free(arr);
    return 0;
}