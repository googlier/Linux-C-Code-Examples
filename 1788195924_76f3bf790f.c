#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *elements;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->elements = (int*)malloc(size * sizeof(int));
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

void bubble_sort(Array *arr) {
    for(int i = 0; i < arr->size - 1; i++) {
        for(int j = 0; j < arr->size - i - 1; j++) {
            if(arr->elements[j] > arr->elements[j + 1]) {
                swap(&arr->elements[j], &arr->elements[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array *arr = create_array(10);
    printf("Original array:\n");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted array:\n");
    print_array(arr);
    free(arr->elements);
    free(arr);
    return 0;
}