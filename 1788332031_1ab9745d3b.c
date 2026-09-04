#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for(int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
    return arr;
}

void print_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Array *arr, int low, int high) {
    int pivot = arr->elements[high];
    int i = (low - 1);
    for(int j = low; j < high; j++) {
        if(arr->elements[j] <= pivot) {
            i++;
            swap(&arr->elements[i], &arr->elements[j]);
        }
    }
    swap(&arr->elements[i + 1], &arr->elements[high]);
    return (i + 1);
}

void quick_sort(Array *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    Array *arr = create_array(10);
    printf("Original array:\n");
    print_array(arr);
    quick_sort(arr, 0, arr->size - 1);
    printf("Sorted array:\n");
    print_array(arr);
    free(arr->elements);
    free(arr);
    return 0;
}