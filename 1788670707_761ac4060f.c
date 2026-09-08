#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *elements;
    int size;
} Array;

void initialize_array(Array *arr, int size) {
    arr->size = size;
    arr->elements = (int *)malloc(size * sizeof(int));
}

void fill_array(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % MAX;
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
    int size;

    printf("Enter the size of the array: ");
    scanf("%d", &size);

    initialize_array(&arr, size);
    fill_array(&arr);
    printf("Original array: ");
    print_array(&arr);

    bubble_sort(&arr);
    printf("Sorted array: ");
    print_array(&arr);

    free(arr.elements);

    return 0;
}