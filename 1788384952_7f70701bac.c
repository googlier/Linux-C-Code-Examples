#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void destroy_array(Array* arr) {
    free(arr->data);
    free(arr);
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Array* arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                swap(&arr->data[j], &arr->data[j + 1]);
            }
        }
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array* arr = create_array(10);
    printf("Original array: ");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    destroy_array(arr);
    return 0;
}