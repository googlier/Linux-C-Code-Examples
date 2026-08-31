#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *elements;
    int size;
} Array;

void initialize_array(Array *arr, int size) {
    arr->elements = (int *)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void display_array(Array *arr) {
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
    Array myArray;
    initialize_array(&myArray, ARRAY_SIZE);
    printf("Original Array:\n");
    display_array(&myArray);
    bubble_sort(&myArray);
    printf("Sorted Array:\n");
    display_array(&myArray);
    free(myArray.elements);
    return 0;
}